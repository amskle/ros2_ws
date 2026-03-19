// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from system_monitor:msg/SystemInfo.idl
// generated code does not contain a copyright notice

#ifndef SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__BUILDER_HPP_
#define SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "system_monitor/msg/detail/system_info__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace system_monitor
{

namespace msg
{

namespace builder
{

class Init_SystemInfo_net_sent_mb
{
public:
  explicit Init_SystemInfo_net_sent_mb(::system_monitor::msg::SystemInfo & msg)
  : msg_(msg)
  {}
  ::system_monitor::msg::SystemInfo net_sent_mb(::system_monitor::msg::SystemInfo::_net_sent_mb_type arg)
  {
    msg_.net_sent_mb = std::move(arg);
    return std::move(msg_);
  }

private:
  ::system_monitor::msg::SystemInfo msg_;
};

class Init_SystemInfo_net_recv_mb
{
public:
  explicit Init_SystemInfo_net_recv_mb(::system_monitor::msg::SystemInfo & msg)
  : msg_(msg)
  {}
  Init_SystemInfo_net_sent_mb net_recv_mb(::system_monitor::msg::SystemInfo::_net_recv_mb_type arg)
  {
    msg_.net_recv_mb = std::move(arg);
    return Init_SystemInfo_net_sent_mb(msg_);
  }

private:
  ::system_monitor::msg::SystemInfo msg_;
};

class Init_SystemInfo_mem_free_mb
{
public:
  explicit Init_SystemInfo_mem_free_mb(::system_monitor::msg::SystemInfo & msg)
  : msg_(msg)
  {}
  Init_SystemInfo_net_recv_mb mem_free_mb(::system_monitor::msg::SystemInfo::_mem_free_mb_type arg)
  {
    msg_.mem_free_mb = std::move(arg);
    return Init_SystemInfo_net_recv_mb(msg_);
  }

private:
  ::system_monitor::msg::SystemInfo msg_;
};

class Init_SystemInfo_mem_total_mb
{
public:
  explicit Init_SystemInfo_mem_total_mb(::system_monitor::msg::SystemInfo & msg)
  : msg_(msg)
  {}
  Init_SystemInfo_mem_free_mb mem_total_mb(::system_monitor::msg::SystemInfo::_mem_total_mb_type arg)
  {
    msg_.mem_total_mb = std::move(arg);
    return Init_SystemInfo_mem_free_mb(msg_);
  }

private:
  ::system_monitor::msg::SystemInfo msg_;
};

class Init_SystemInfo_mem_percent
{
public:
  explicit Init_SystemInfo_mem_percent(::system_monitor::msg::SystemInfo & msg)
  : msg_(msg)
  {}
  Init_SystemInfo_mem_total_mb mem_percent(::system_monitor::msg::SystemInfo::_mem_percent_type arg)
  {
    msg_.mem_percent = std::move(arg);
    return Init_SystemInfo_mem_total_mb(msg_);
  }

private:
  ::system_monitor::msg::SystemInfo msg_;
};

class Init_SystemInfo_cpu_percent
{
public:
  explicit Init_SystemInfo_cpu_percent(::system_monitor::msg::SystemInfo & msg)
  : msg_(msg)
  {}
  Init_SystemInfo_mem_percent cpu_percent(::system_monitor::msg::SystemInfo::_cpu_percent_type arg)
  {
    msg_.cpu_percent = std::move(arg);
    return Init_SystemInfo_mem_percent(msg_);
  }

private:
  ::system_monitor::msg::SystemInfo msg_;
};

class Init_SystemInfo_hostname
{
public:
  explicit Init_SystemInfo_hostname(::system_monitor::msg::SystemInfo & msg)
  : msg_(msg)
  {}
  Init_SystemInfo_cpu_percent hostname(::system_monitor::msg::SystemInfo::_hostname_type arg)
  {
    msg_.hostname = std::move(arg);
    return Init_SystemInfo_cpu_percent(msg_);
  }

private:
  ::system_monitor::msg::SystemInfo msg_;
};

class Init_SystemInfo_stamp
{
public:
  Init_SystemInfo_stamp()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_SystemInfo_hostname stamp(::system_monitor::msg::SystemInfo::_stamp_type arg)
  {
    msg_.stamp = std::move(arg);
    return Init_SystemInfo_hostname(msg_);
  }

private:
  ::system_monitor::msg::SystemInfo msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::system_monitor::msg::SystemInfo>()
{
  return system_monitor::msg::builder::Init_SystemInfo_stamp();
}

}  // namespace system_monitor

#endif  // SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__BUILDER_HPP_
