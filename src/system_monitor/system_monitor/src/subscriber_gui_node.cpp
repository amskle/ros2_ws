/**
 * @file subscriber_gui_node.cpp
 * @brief ROS 2 系统信息订阅者节点（Qt 图形界面）
 */

#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QProgressBar>
#include <QGroupBox>
#include <QFrame>
#include <QPainter>
#include <QPainterPath>
#include <QFont>
#include <QFontDatabase>
#include <QObject>
#include <QMetaObject>

#include <rclcpp/rclcpp.hpp>
#include "system_monitor/msg/system_info.hpp"

#include <thread>
#include <deque>
#include <ctime>
#include <string>

using SystemInfo = system_monitor::msg::SystemInfo;

static QFont chineseFont(int pixelSize = 13)
{
    static const QStringList candidates = {
        "Noto Sans CJK SC", "Noto Sans SC",
        "WenQuanYi Micro Hei", "WenQuanYi Zen Hei",
        "Source Han Sans CN", "Droid Sans Fallback",
        "AR PL UMing CN", "Microsoft YaHei", "SimHei"
    };
    QFontDatabase db;
    for (const auto &name : candidates) {
        if (db.families().contains(name)) {
            QFont f(name);
            f.setPixelSize(pixelSize);
            return f;
        }
    }
    QFont f; f.setPixelSize(pixelSize); return f;
}

class LineChart : public QWidget
{
    Q_OBJECT
public:
    LineChart(const QString &title, const QColor &color, QWidget *parent = nullptr)
        : QWidget(parent), title_(title), color_(color)
    { setMinimumSize(300, 130); setMaximumHeight(150); }

    void addPoint(double v)
    {
        if ((int)data_.size() >= MAX_POINTS) data_.pop_front();
        data_.push_back(v);
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        int W = width(), H = height();
        const int LPAD = 36, BPAD = 24;

        p.fillRect(rect(), QColor(30, 35, 48));

        p.setFont(chineseFont(10));
        for (int i = 0; i <= 4; ++i) {
            int gy = LPAD + (H - LPAD - BPAD) * i / 4;
            p.setPen(QPen(QColor(60,65,80), 1, Qt::DotLine));
            p.drawLine(LPAD, gy, W - 6, gy);
            p.setPen(QColor(140,145,165));
            p.drawText(2, gy + 4, QString("%1%").arg(100 - i * 25));
        }

        QFont tf = chineseFont(12); tf.setBold(true);
        p.setFont(tf); p.setPen(QColor(200,210,230));
        p.drawText(LPAD, H - 6, title_);

        if ((int)data_.size() < 2) return;

        int N = (int)data_.size();
        auto xOf = [&](int i) {
            return (double)LPAD + (double)i / (MAX_POINTS-1) * (W - LPAD - 6);
        };
        auto yOf = [&](double v) {
            return (double)LPAD + (1.0 - v/100.0) * (H - LPAD - BPAD - 4);
        };


        QPainterPath area;
        area.moveTo(xOf(0), H - BPAD - 4);
        for (int i = 0; i < N; ++i) area.lineTo(xOf(i), yOf(data_[i]));
        area.lineTo(xOf(N-1), H - BPAD - 4);
        area.closeSubpath();
        QColor fc = color_; fc.setAlpha(55);
        p.fillPath(area, fc);


        QPainterPath line;
        line.moveTo(xOf(0), yOf(data_[0]));
        for (int i = 1; i < N; ++i) line.lineTo(xOf(i), yOf(data_[i]));
        p.setPen(QPen(color_, 2.2)); p.drawPath(line);

        // 最新值标注
        double cx = xOf(N-1), cy = yOf(data_.back());
        p.setBrush(color_); p.setPen(Qt::NoPen);
        p.drawEllipse(QPointF(cx, cy), 5, 5);
        p.setPen(color_);
        QFont vf = chineseFont(11); vf.setBold(true); p.setFont(vf);
        p.drawText(QPointF(cx-24, cy-9),
                   QString::number(data_.back(),'f',1) + "%");
    }

private:
    static constexpr int MAX_POINTS = 60;
    QString title_;
    QColor  color_;
    std::deque<double> data_;
};


class InfoCard : public QFrame
{
    Q_OBJECT
public:
    InfoCard(const QString &label, const QString &unit = "", QWidget *parent = nullptr)
        : QFrame(parent), unit_(unit)
    {
        setStyleSheet(
            "QFrame{background:#1e2230;border-radius:8px;border:1px solid #2e3350;}");
        setMinimumHeight(72);
        auto *vb = new QVBoxLayout(this);
        vb->setContentsMargins(12, 8, 12, 8);

        lbLabel_ = new QLabel(label, this);
        lbLabel_->setFont(chineseFont(11));
        lbLabel_->setStyleSheet("color:#8892b0;background:transparent;border:none;");

        lbValue_ = new QLabel("--", this);
        lbValue_->setFont(chineseFont(20));
        lbValue_->setStyleSheet(
            "color:#cdd6f4;font-weight:bold;background:transparent;border:none;");

        vb->addWidget(lbLabel_);
        vb->addWidget(lbValue_);
    }
    void setValue(const QString &v)
    { lbValue_->setText(unit_.isEmpty() ? v : v + " " + unit_); }

private:
    QLabel *lbLabel_, *lbValue_;
    QString unit_;
};


class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr) : QMainWindow(parent)
    {
        // setWindowTitle(QString::fromUtf8(u8"ROS2 系统状态监控"));
        setWindowTitle(tr("ROS2 system-monitor"));
        setMinimumSize(840, 660);
        setStyleSheet("QMainWindow,QWidget{background:#13151f;}");
        buildUi();
    }


public slots:
    void onSystemInfo(double cpu, double mem,
                      double memTotal, double memFree,
                      double netRecv,  double netSent,
                      QString host,    QString ts)
    {
        statusLabel_->setText(QString::fromUtf8("● 已连接"));
        statusLabel_->setStyleSheet("color:#a6e3a1;");

        cardHostname_->setValue(host);
        cardTimestamp_->setValue(ts);
        cardNetRecv_->setValue(QString::number(netRecv, 'f', 2));
        cardNetSent_->setValue(QString::number(netSent, 'f', 2));

        cpuBar_->setValue((int)(cpu + 0.5));
        cpuLabel_->setText(QString::number(cpu,'f',1) + " %");
        cpuChart_->addPoint(cpu);

        memBar_->setValue((int)(mem + 0.5));
        memLabel_->setText(QString::number(mem,'f',1) + " %");
        memChart_->addPoint(mem);

        cardMemTotal_->setValue(QString::number(memTotal,'f',0));
        cardMemFree_->setValue(QString::number(memFree, 'f',0));
    }

private:
    void buildUi()
    {
        auto *c    = new QWidget(this); setCentralWidget(c);
        auto *root = new QVBoxLayout(c);
        root->setContentsMargins(16,12,16,12); root->setSpacing(10);

        // 标题栏
        auto *tb = new QHBoxLayout;
        auto *ttl = new QLabel(QString::fromUtf8("⚙  系统状态监控面板"), c);
        ttl->setFont(chineseFont(18));
        ttl->setStyleSheet("color:#cba6f7;font-weight:bold;");
        statusLabel_ = new QLabel(QString::fromUtf8("● 等待数据..."), c);
        statusLabel_->setFont(chineseFont(12));
        statusLabel_->setStyleSheet("color:#f38ba8;");
        tb->addWidget(ttl); tb->addStretch(); tb->addWidget(statusLabel_);
        root->addLayout(tb);

        auto *sep = new QFrame(c);
        sep->setFrameShape(QFrame::HLine);
        sep->setStyleSheet("color:#2e3350;");
        root->addWidget(sep);

        // 信息卡片
        auto *cr = new QHBoxLayout; cr->setSpacing(10);
        cardHostname_  = new InfoCard(QString::fromUtf8("主机名称"), "",   c);
        cardTimestamp_ = new InfoCard(QString::fromUtf8("更新时间"), "",   c);
        cardNetRecv_   = new InfoCard(QString::fromUtf8("网络接收"), "MB", c);
        cardNetSent_   = new InfoCard(QString::fromUtf8("网络发送"), "MB", c);
        cr->addWidget(cardHostname_); cr->addWidget(cardTimestamp_);
        cr->addWidget(cardNetRecv_);  cr->addWidget(cardNetSent_);
        root->addLayout(cr);

        root->addWidget(buildGroup(
            QString::fromUtf8("CPU 使用率"),
            QColor(203,166,247), cpuBar_, cpuChart_, cpuLabel_, c));

        root->addWidget(buildGroup(
            QString::fromUtf8("内存使用率"),
            QColor(137,220,235), memBar_, memChart_, memLabel_, c));

        // 内存详情
        auto *mr = new QHBoxLayout;
        cardMemTotal_ = new InfoCard(QString::fromUtf8("内存总大小"), "MB", c);
        cardMemFree_  = new InfoCard(QString::fromUtf8("剩余内存"),   "MB", c);
        mr->addWidget(cardMemTotal_); mr->addWidget(cardMemFree_);
        mr->addStretch();
        root->addLayout(mr);
        root->addStretch();
    }

    QGroupBox *buildGroup(const QString &name, const QColor &color,
                          QProgressBar *&bar, LineChart *&chart,
                          QLabel *&pctLbl, QWidget *parent)
    {
        auto *grp = new QGroupBox(name, parent);
        grp->setFont(chineseFont(13));
        grp->setStyleSheet(
            "QGroupBox{color:#cdd6f4;font-weight:bold;"
            "border:1px solid #2e3350;border-radius:8px;"
            "margin-top:8px;padding:6px;}"
            "QGroupBox::title{subcontrol-origin:margin;left:10px;}");

        auto *hb = new QHBoxLayout(grp);
        auto *lc = new QVBoxLayout;

        pctLbl = new QLabel("0.0 %", parent);
        pctLbl->setFont(chineseFont(28));
        pctLbl->setAlignment(Qt::AlignCenter);
        pctLbl->setStyleSheet(
            QString("color:%1;font-weight:bold;").arg(color.name()));

        bar = new QProgressBar(parent);
        bar->setRange(0,100); bar->setValue(0);
        bar->setTextVisible(false); bar->setFixedHeight(18);
        bar->setStyleSheet(
            QString("QProgressBar{background:#2e3350;border-radius:9px;}"
                    "QProgressBar::chunk{background:%1;border-radius:9px;}")
                .arg(color.name()));

        lc->addWidget(pctLbl); lc->addWidget(bar);
        hb->addLayout(lc);

        chart = new LineChart(
            name + QString::fromUtf8(" 历史"), color, parent);
        hb->addWidget(chart, 1);
        return grp;
    }

    // 控件成员
    QLabel       *statusLabel_  = nullptr;
    InfoCard     *cardHostname_ = nullptr;
    InfoCard     *cardTimestamp_= nullptr;
    InfoCard     *cardNetRecv_  = nullptr;
    InfoCard     *cardNetSent_  = nullptr;
    InfoCard     *cardMemTotal_ = nullptr;
    InfoCard     *cardMemFree_  = nullptr;
    QProgressBar *cpuBar_  = nullptr, *memBar_  = nullptr;
    QLabel       *cpuLabel_= nullptr, *memLabel_= nullptr;
    LineChart    *cpuChart_= nullptr, *memChart_= nullptr;
};


class SystemInfoSubscriber : public rclcpp::Node
{
public:
    SystemInfoSubscriber(MainWindow *win)
    : Node("system_info_subscriber"), win_(win)
    {
        sub_ = this->create_subscription<SystemInfo>(
            "/system_info", 10,
            [this](const SystemInfo::SharedPtr msg) { onMsg(msg); });

        RCLCPP_INFO(this->get_logger(),
            "系统信息订阅者已启动，正在监听 /system_info ...");
    }

private:
    void onMsg(const SystemInfo::SharedPtr msg)
    {
        // 格式化时间
        std::time_t t = static_cast<std::time_t>(msg->stamp.sec);
        char buf[32];
        std::strftime(buf, sizeof(buf), "%H:%M:%S", std::localtime(&t));

        QMetaObject::invokeMethod(
            win_,
            "onSystemInfo",
            Qt::QueuedConnection,
            Q_ARG(double,  (double)msg->cpu_percent),
            Q_ARG(double,  (double)msg->mem_percent),
            Q_ARG(double,  msg->mem_total_mb),
            Q_ARG(double,  msg->mem_free_mb),
            Q_ARG(double,  msg->net_recv_mb),
            Q_ARG(double,  msg->net_sent_mb),
            Q_ARG(QString, QString::fromStdString(msg->hostname)),
            Q_ARG(QString, QString::fromLocal8Bit(buf))
        );
    }

    rclcpp::Subscription<SystemInfo>::SharedPtr sub_;
    MainWindow *win_;
};


int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setFont(chineseFont(13));
    app.setStyle("Fusion");

    QPalette pal;
    pal.setColor(QPalette::Window,     QColor(19,21,31));
    pal.setColor(QPalette::WindowText, QColor(205,214,244));
    pal.setColor(QPalette::Base,       QColor(30,35,48));
    pal.setColor(QPalette::Text,       QColor(205,214,244));
    app.setPalette(pal);

    MainWindow win;
    win.show();

    rclcpp::init(argc, argv);
    auto node = std::make_shared<SystemInfoSubscriber>(&win);

    std::thread rosThread([&node]() {
        rclcpp::spin(node);
        rclcpp::shutdown();
    });
    rosThread.detach();

    return app.exec();
}

#include "subscriber_gui_node.moc"
