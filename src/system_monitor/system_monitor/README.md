# system_monitor —— ROS 2 系统状态监控

## 项目结构

```
system_monitor/
├── msg/
│   └── SystemInfo.msg          # 自定义消息类型
├── src/
│   ├── publisher_node.cpp      # 发布者：读取并发布系统状态
│   └── subscriber_gui_node.cpp # 订阅者：Qt 图形界面展示
├── CMakeLists.txt
├── package.xml
└── README.md
```

## 自定义消息字段说明

| 字段           | 类型     | 说明           |
|----------------|----------|----------------|
| stamp          | Time     | 记录时间戳     |
| hostname       | string   | 主机名称       |
| cpu_percent    | float32  | CPU 使用率 (%) |
| mem_percent    | float32  | 内存使用率 (%) |
| mem_total_mb   | float64  | 内存总大小 MB  |
| mem_free_mb    | float64  | 剩余内存 MB    |
| net_recv_mb    | float64  | 累计接收量 MB  |
| net_sent_mb    | float64  | 累计发送量 MB  |

---

## 编译步骤

```bash
# 1. 将 system_monitor 目录放入 ROS 2 工作空间
mkdir -p ~/ros2_ws/src
cp -r system_monitor ~/ros2_ws/src/

# 2. 安装依赖（Ubuntu）
sudo apt update
sudo apt install -y qtbase5-dev libqt5widgets5

# 3. 编译
cd ~/ros2_ws
colcon build --packages-select system_monitor
source install/setup.bash
```

---

## 运行步骤

打开两个终端：

### 终端 1 — 启动发布者

```bash
source ~/ros2_ws/install/setup.bash
ros2 run system_monitor publisher_node
```

输出示例：
```
[INFO] [system_info_publisher]: [ubuntu] CPU:12.3% | MEM:45.6%(7340/16075MB) | NET ↓1024.50MB ↑256.30MB
```

### 终端 2 — 启动 Qt 订阅者界面

```bash
source ~/ros2_ws/install/setup.bash
ros2 run system_monitor subscriber_gui_node
```

---

## 验证话题

```bash
# 查看话题列表
ros2 topic list

# 查看消息内容
ros2 topic echo /system_info

# 查看发布频率
ros2 topic hz /system_info
```

---

## 实现原理

### 发布者（publisher_node.cpp）

| 数据来源           | 读取内容           |
|--------------------|--------------------|
| `/proc/stat`       | CPU 各状态时间片   |
| `/proc/meminfo`    | 内存总量与可用量   |
| `/proc/net/dev`    | 各网卡收发字节数   |
| `gethostname()`    | 主机名             |
| `rclcpp::Clock`    | ROS 时间戳         |

CPU 使用率计算：两次采样之间的 `(1 - delta_idle / delta_total) × 100%`

### 订阅者（subscriber_gui_node.cpp）

- ROS 2 spin 运行在**独立线程**，通过 `mutex` 安全传递消息给主线程
- Qt 主线程每 200 ms 通过 `QTimer` 轮询新数据并刷新界面
- 界面包含：信息卡片、进度条、历史折线图（60 秒滚动窗口）

---
