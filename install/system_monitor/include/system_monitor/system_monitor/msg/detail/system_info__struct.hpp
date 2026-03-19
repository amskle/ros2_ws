// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from system_monitor:msg/SystemInfo.idl
// generated code does not contain a copyright notice

#ifndef SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__STRUCT_HPP_
#define SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__system_monitor__msg__SystemInfo __attribute__((deprecated))
#else
# define DEPRECATED__system_monitor__msg__SystemInfo __declspec(deprecated)
#endif

namespace system_monitor
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct SystemInfo_
{
  using Type = SystemInfo_<ContainerAllocator>;

  explicit SystemInfo_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->hostname = "";
      this->cpu_percent = 0.0f;
      this->mem_percent = 0.0f;
      this->mem_total_mb = 0.0;
      this->mem_free_mb = 0.0;
      this->net_recv_mb = 0.0;
      this->net_sent_mb = 0.0;
    }
  }

  explicit SystemInfo_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : stamp(_alloc, _init),
    hostname(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->hostname = "";
      this->cpu_percent = 0.0f;
      this->mem_percent = 0.0f;
      this->mem_total_mb = 0.0;
      this->mem_free_mb = 0.0;
      this->net_recv_mb = 0.0;
      this->net_sent_mb = 0.0;
    }
  }

  // field types and members
  using _stamp_type =
    builtin_interfaces::msg::Time_<ContainerAllocator>;
  _stamp_type stamp;
  using _hostname_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _hostname_type hostname;
  using _cpu_percent_type =
    float;
  _cpu_percent_type cpu_percent;
  using _mem_percent_type =
    float;
  _mem_percent_type mem_percent;
  using _mem_total_mb_type =
    double;
  _mem_total_mb_type mem_total_mb;
  using _mem_free_mb_type =
    double;
  _mem_free_mb_type mem_free_mb;
  using _net_recv_mb_type =
    double;
  _net_recv_mb_type net_recv_mb;
  using _net_sent_mb_type =
    double;
  _net_sent_mb_type net_sent_mb;

  // setters for named parameter idiom
  Type & set__stamp(
    const builtin_interfaces::msg::Time_<ContainerAllocator> & _arg)
  {
    this->stamp = _arg;
    return *this;
  }
  Type & set__hostname(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->hostname = _arg;
    return *this;
  }
  Type & set__cpu_percent(
    const float & _arg)
  {
    this->cpu_percent = _arg;
    return *this;
  }
  Type & set__mem_percent(
    const float & _arg)
  {
    this->mem_percent = _arg;
    return *this;
  }
  Type & set__mem_total_mb(
    const double & _arg)
  {
    this->mem_total_mb = _arg;
    return *this;
  }
  Type & set__mem_free_mb(
    const double & _arg)
  {
    this->mem_free_mb = _arg;
    return *this;
  }
  Type & set__net_recv_mb(
    const double & _arg)
  {
    this->net_recv_mb = _arg;
    return *this;
  }
  Type & set__net_sent_mb(
    const double & _arg)
  {
    this->net_sent_mb = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    system_monitor::msg::SystemInfo_<ContainerAllocator> *;
  using ConstRawPtr =
    const system_monitor::msg::SystemInfo_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<system_monitor::msg::SystemInfo_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<system_monitor::msg::SystemInfo_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      system_monitor::msg::SystemInfo_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<system_monitor::msg::SystemInfo_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      system_monitor::msg::SystemInfo_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<system_monitor::msg::SystemInfo_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<system_monitor::msg::SystemInfo_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<system_monitor::msg::SystemInfo_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__system_monitor__msg__SystemInfo
    std::shared_ptr<system_monitor::msg::SystemInfo_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__system_monitor__msg__SystemInfo
    std::shared_ptr<system_monitor::msg::SystemInfo_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const SystemInfo_ & other) const
  {
    if (this->stamp != other.stamp) {
      return false;
    }
    if (this->hostname != other.hostname) {
      return false;
    }
    if (this->cpu_percent != other.cpu_percent) {
      return false;
    }
    if (this->mem_percent != other.mem_percent) {
      return false;
    }
    if (this->mem_total_mb != other.mem_total_mb) {
      return false;
    }
    if (this->mem_free_mb != other.mem_free_mb) {
      return false;
    }
    if (this->net_recv_mb != other.net_recv_mb) {
      return false;
    }
    if (this->net_sent_mb != other.net_sent_mb) {
      return false;
    }
    return true;
  }
  bool operator!=(const SystemInfo_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct SystemInfo_

// alias to use template instance with default allocator
using SystemInfo =
  system_monitor::msg::SystemInfo_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace system_monitor

#endif  // SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__STRUCT_HPP_
