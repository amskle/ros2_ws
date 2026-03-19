/**
 * @file publisher_node.cpp
 * @brief ROS 2 系统信息发布者节点
 *
 * 功能：周期性读取系统实时状态信息并发布到话题 /system_info
 * 读取内容：时间戳、主机名、CPU使用率、内存使用率、
 *           内存总大小、剩余内存、网络收发数据量
 */

#include <rclcpp/rclcpp.hpp>
#include "system_monitor/msg/system_info.hpp"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <chrono>
#include <unistd.h>

using namespace std::chrono_literals;


struct CpuTimes {
    long long user, nice, system, idle, iowait, irq, softirq, steal;

    long long total() const {
        return user + nice + system + idle + iowait + irq + softirq + steal;
    }
    long long idle_total() const {
        return idle + iowait;
    }
};

bool read_cpu_times(CpuTimes &ct)
{
    std::ifstream ifs("/proc/stat");
    if (!ifs.is_open()) return false;

    std::string line;
    std::getline(ifs, line);
    std::istringstream ss(line);
    std::string tag;
    ss >> tag >> ct.user >> ct.nice >> ct.system >> ct.idle
       >> ct.iowait >> ct.irq >> ct.softirq >> ct.steal;
    return true;
}

struct MemInfo {
    double total_mb = 0.0;
    double free_mb  = 0.0;
    double percent  = 0.0;
};

bool read_mem_info(MemInfo &mi)
{
    std::ifstream ifs("/proc/meminfo");
    if (!ifs.is_open()) return false;

    long long mem_total_kb = 0, mem_available_kb = 0;
    std::string key;
    long long value;
    std::string unit;

    while (ifs >> key >> value >> unit) {
        if (key == "MemTotal:")     mem_total_kb     = value;
        if (key == "MemAvailable:") mem_available_kb = value;
        if (mem_total_kb && mem_available_kb) break;
    }

    if (mem_total_kb == 0) return false;

    mi.total_mb = mem_total_kb / 1024.0;
    mi.free_mb  = mem_available_kb / 1024.0;
    mi.percent  = (1.0 - static_cast<double>(mem_available_kb) / mem_total_kb) * 100.0;
    return true;
}


struct NetInfo {
    double recv_mb = 0.0;
    double sent_mb = 0.0;
};

bool read_net_info(NetInfo &ni)
{
    std::ifstream ifs("/proc/net/dev");
    if (!ifs.is_open()) return false;

    std::string line;
    std::getline(ifs, line);
    std::getline(ifs, line);

    long long total_recv = 0, total_sent = 0;
    while (std::getline(ifs, line)) {
        std::istringstream ss(line);
        std::string iface;
        ss >> iface;

        if (!iface.empty() && iface.back() == ':') iface.pop_back();
        if (iface == "lo") continue;

        long long recv_bytes, dummy;

        long long sent_bytes;
        ss >> recv_bytes         // recv bytes
           >> dummy >> dummy >> dummy >> dummy >> dummy >> dummy >> dummy
           >> sent_bytes;        // sent bytes

        total_recv += recv_bytes;
        total_sent += sent_bytes;
    }

    ni.recv_mb = total_recv / (1024.0 * 1024.0);
    ni.sent_mb = total_sent / (1024.0 * 1024.0);
    return true;
}


class SystemInfoPublisher : public rclcpp::Node
{
public:
    SystemInfoPublisher()
    : Node("system_info_publisher")
    {

        publisher_ = this->create_publisher<system_monitor::msg::SystemInfo>(
            "/system_info", 10);

        // 1 秒定时器
        timer_ = this->create_wall_timer(
            1000ms, std::bind(&SystemInfoPublisher::timer_callback, this));

        read_cpu_times(prev_cpu_);

        RCLCPP_INFO(this->get_logger(),
            "系统信息发布者已启动，正在向 /system_info 发布数据...");
    }

private:
    void timer_callback()
    {
        auto msg = system_monitor::msg::SystemInfo();


        auto now = this->get_clock()->now();
        msg.stamp.sec     = static_cast<int32_t>(now.seconds());
        msg.stamp.nanosec = static_cast<uint32_t>(now.nanoseconds() % 1'000'000'000LL);


        char hostname_buf[256] = {};
        gethostname(hostname_buf, sizeof(hostname_buf));
        msg.hostname = std::string(hostname_buf);


        CpuTimes curr_cpu;
        if (read_cpu_times(curr_cpu)) {
            long long delta_total = curr_cpu.total()      - prev_cpu_.total();
            long long delta_idle  = curr_cpu.idle_total() - prev_cpu_.idle_total();
            if (delta_total > 0) {
                msg.cpu_percent = static_cast<float>(
                    (1.0 - static_cast<double>(delta_idle) / delta_total) * 100.0);
            }
            prev_cpu_ = curr_cpu;
        }


        MemInfo mi;
        if (read_mem_info(mi)) {
            msg.mem_percent  = static_cast<float>(mi.percent);
            msg.mem_total_mb = mi.total_mb;
            msg.mem_free_mb  = mi.free_mb;
        }


        NetInfo ni;
        if (read_net_info(ni)) {
            msg.net_recv_mb = ni.recv_mb;
            msg.net_sent_mb = ni.sent_mb;
        }

        publisher_->publish(msg);

        RCLCPP_INFO(this->get_logger(),
            "[%s] CPU:%.1f%% | MEM:%.1f%%(%.0f/%.0fMB) | NET ↓%.2fMB ↑%.2fMB",
            msg.hostname.c_str(),
            msg.cpu_percent,
            msg.mem_percent, msg.mem_total_mb - msg.mem_free_mb, msg.mem_total_mb,
            msg.net_recv_mb, msg.net_sent_mb);
    }

    rclcpp::Publisher<system_monitor::msg::SystemInfo>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    CpuTimes prev_cpu_{};
};


int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SystemInfoPublisher>());
    rclcpp::shutdown();
    return 0;
}
