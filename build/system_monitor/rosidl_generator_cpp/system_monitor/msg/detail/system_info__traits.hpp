// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from system_monitor:msg/SystemInfo.idl
// generated code does not contain a copyright notice

#ifndef SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__TRAITS_HPP_
#define SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "system_monitor/msg/detail/system_info__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__traits.hpp"

namespace system_monitor
{

namespace msg
{

inline void to_flow_style_yaml(
  const SystemInfo & msg,
  std::ostream & out)
{
  out << "{";
  // member: stamp
  {
    out << "stamp: ";
    to_flow_style_yaml(msg.stamp, out);
    out << ", ";
  }

  // member: hostname
  {
    out << "hostname: ";
    rosidl_generator_traits::value_to_yaml(msg.hostname, out);
    out << ", ";
  }

  // member: cpu_percent
  {
    out << "cpu_percent: ";
    rosidl_generator_traits::value_to_yaml(msg.cpu_percent, out);
    out << ", ";
  }

  // member: mem_percent
  {
    out << "mem_percent: ";
    rosidl_generator_traits::value_to_yaml(msg.mem_percent, out);
    out << ", ";
  }

  // member: mem_total_mb
  {
    out << "mem_total_mb: ";
    rosidl_generator_traits::value_to_yaml(msg.mem_total_mb, out);
    out << ", ";
  }

  // member: mem_free_mb
  {
    out << "mem_free_mb: ";
    rosidl_generator_traits::value_to_yaml(msg.mem_free_mb, out);
    out << ", ";
  }

  // member: net_recv_mb
  {
    out << "net_recv_mb: ";
    rosidl_generator_traits::value_to_yaml(msg.net_recv_mb, out);
    out << ", ";
  }

  // member: net_sent_mb
  {
    out << "net_sent_mb: ";
    rosidl_generator_traits::value_to_yaml(msg.net_sent_mb, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const SystemInfo & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: stamp
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "stamp:\n";
    to_block_style_yaml(msg.stamp, out, indentation + 2);
  }

  // member: hostname
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "hostname: ";
    rosidl_generator_traits::value_to_yaml(msg.hostname, out);
    out << "\n";
  }

  // member: cpu_percent
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cpu_percent: ";
    rosidl_generator_traits::value_to_yaml(msg.cpu_percent, out);
    out << "\n";
  }

  // member: mem_percent
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mem_percent: ";
    rosidl_generator_traits::value_to_yaml(msg.mem_percent, out);
    out << "\n";
  }

  // member: mem_total_mb
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mem_total_mb: ";
    rosidl_generator_traits::value_to_yaml(msg.mem_total_mb, out);
    out << "\n";
  }

  // member: mem_free_mb
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mem_free_mb: ";
    rosidl_generator_traits::value_to_yaml(msg.mem_free_mb, out);
    out << "\n";
  }

  // member: net_recv_mb
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "net_recv_mb: ";
    rosidl_generator_traits::value_to_yaml(msg.net_recv_mb, out);
    out << "\n";
  }

  // member: net_sent_mb
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "net_sent_mb: ";
    rosidl_generator_traits::value_to_yaml(msg.net_sent_mb, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const SystemInfo & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace system_monitor

namespace rosidl_generator_traits
{

[[deprecated("use system_monitor::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const system_monitor::msg::SystemInfo & msg,
  std::ostream & out, size_t indentation = 0)
{
  system_monitor::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use system_monitor::msg::to_yaml() instead")]]
inline std::string to_yaml(const system_monitor::msg::SystemInfo & msg)
{
  return system_monitor::msg::to_yaml(msg);
}

template<>
inline const char * data_type<system_monitor::msg::SystemInfo>()
{
  return "system_monitor::msg::SystemInfo";
}

template<>
inline const char * name<system_monitor::msg::SystemInfo>()
{
  return "system_monitor/msg/SystemInfo";
}

template<>
struct has_fixed_size<system_monitor::msg::SystemInfo>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<system_monitor::msg::SystemInfo>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<system_monitor::msg::SystemInfo>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__TRAITS_HPP_
