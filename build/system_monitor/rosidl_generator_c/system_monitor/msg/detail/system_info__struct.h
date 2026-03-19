// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from system_monitor:msg/SystemInfo.idl
// generated code does not contain a copyright notice

#ifndef SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__STRUCT_H_
#define SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'stamp'
#include "builtin_interfaces/msg/detail/time__struct.h"
// Member 'hostname'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/SystemInfo in the package system_monitor.
/**
  * 系统信息自定义消息
 */
typedef struct system_monitor__msg__SystemInfo
{
  /// 记录信息的时间
  builtin_interfaces__msg__Time stamp;
  /// 主机名称
  rosidl_runtime_c__String hostname;
  /// CPU使用率 (%)
  float cpu_percent;
  /// 内存使用率 (%)
  float mem_percent;
  /// 内存总大小 (MB)
  double mem_total_mb;
  /// 剩余内存 (MB)
  double mem_free_mb;
  /// 网络累计接收数据量 (MB)
  double net_recv_mb;
  /// 网络累计发送数据量 (MB)
  double net_sent_mb;
} system_monitor__msg__SystemInfo;

// Struct for a sequence of system_monitor__msg__SystemInfo.
typedef struct system_monitor__msg__SystemInfo__Sequence
{
  system_monitor__msg__SystemInfo * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} system_monitor__msg__SystemInfo__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // SYSTEM_MONITOR__MSG__DETAIL__SYSTEM_INFO__STRUCT_H_
