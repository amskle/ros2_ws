// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from system_monitor:msg/SystemInfo.idl
// generated code does not contain a copyright notice
#include "system_monitor/msg/detail/system_info__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `stamp`
#include "builtin_interfaces/msg/detail/time__functions.h"
// Member `hostname`
#include "rosidl_runtime_c/string_functions.h"

bool
system_monitor__msg__SystemInfo__init(system_monitor__msg__SystemInfo * msg)
{
  if (!msg) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__init(&msg->stamp)) {
    system_monitor__msg__SystemInfo__fini(msg);
    return false;
  }
  // hostname
  if (!rosidl_runtime_c__String__init(&msg->hostname)) {
    system_monitor__msg__SystemInfo__fini(msg);
    return false;
  }
  // cpu_percent
  // mem_percent
  // mem_total_mb
  // mem_free_mb
  // net_recv_mb
  // net_sent_mb
  return true;
}

void
system_monitor__msg__SystemInfo__fini(system_monitor__msg__SystemInfo * msg)
{
  if (!msg) {
    return;
  }
  // stamp
  builtin_interfaces__msg__Time__fini(&msg->stamp);
  // hostname
  rosidl_runtime_c__String__fini(&msg->hostname);
  // cpu_percent
  // mem_percent
  // mem_total_mb
  // mem_free_mb
  // net_recv_mb
  // net_sent_mb
}

bool
system_monitor__msg__SystemInfo__are_equal(const system_monitor__msg__SystemInfo * lhs, const system_monitor__msg__SystemInfo * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__are_equal(
      &(lhs->stamp), &(rhs->stamp)))
  {
    return false;
  }
  // hostname
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->hostname), &(rhs->hostname)))
  {
    return false;
  }
  // cpu_percent
  if (lhs->cpu_percent != rhs->cpu_percent) {
    return false;
  }
  // mem_percent
  if (lhs->mem_percent != rhs->mem_percent) {
    return false;
  }
  // mem_total_mb
  if (lhs->mem_total_mb != rhs->mem_total_mb) {
    return false;
  }
  // mem_free_mb
  if (lhs->mem_free_mb != rhs->mem_free_mb) {
    return false;
  }
  // net_recv_mb
  if (lhs->net_recv_mb != rhs->net_recv_mb) {
    return false;
  }
  // net_sent_mb
  if (lhs->net_sent_mb != rhs->net_sent_mb) {
    return false;
  }
  return true;
}

bool
system_monitor__msg__SystemInfo__copy(
  const system_monitor__msg__SystemInfo * input,
  system_monitor__msg__SystemInfo * output)
{
  if (!input || !output) {
    return false;
  }
  // stamp
  if (!builtin_interfaces__msg__Time__copy(
      &(input->stamp), &(output->stamp)))
  {
    return false;
  }
  // hostname
  if (!rosidl_runtime_c__String__copy(
      &(input->hostname), &(output->hostname)))
  {
    return false;
  }
  // cpu_percent
  output->cpu_percent = input->cpu_percent;
  // mem_percent
  output->mem_percent = input->mem_percent;
  // mem_total_mb
  output->mem_total_mb = input->mem_total_mb;
  // mem_free_mb
  output->mem_free_mb = input->mem_free_mb;
  // net_recv_mb
  output->net_recv_mb = input->net_recv_mb;
  // net_sent_mb
  output->net_sent_mb = input->net_sent_mb;
  return true;
}

system_monitor__msg__SystemInfo *
system_monitor__msg__SystemInfo__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  system_monitor__msg__SystemInfo * msg = (system_monitor__msg__SystemInfo *)allocator.allocate(sizeof(system_monitor__msg__SystemInfo), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(system_monitor__msg__SystemInfo));
  bool success = system_monitor__msg__SystemInfo__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
system_monitor__msg__SystemInfo__destroy(system_monitor__msg__SystemInfo * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    system_monitor__msg__SystemInfo__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
system_monitor__msg__SystemInfo__Sequence__init(system_monitor__msg__SystemInfo__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  system_monitor__msg__SystemInfo * data = NULL;

  if (size) {
    data = (system_monitor__msg__SystemInfo *)allocator.zero_allocate(size, sizeof(system_monitor__msg__SystemInfo), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = system_monitor__msg__SystemInfo__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        system_monitor__msg__SystemInfo__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
system_monitor__msg__SystemInfo__Sequence__fini(system_monitor__msg__SystemInfo__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      system_monitor__msg__SystemInfo__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

system_monitor__msg__SystemInfo__Sequence *
system_monitor__msg__SystemInfo__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  system_monitor__msg__SystemInfo__Sequence * array = (system_monitor__msg__SystemInfo__Sequence *)allocator.allocate(sizeof(system_monitor__msg__SystemInfo__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = system_monitor__msg__SystemInfo__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
system_monitor__msg__SystemInfo__Sequence__destroy(system_monitor__msg__SystemInfo__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    system_monitor__msg__SystemInfo__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
system_monitor__msg__SystemInfo__Sequence__are_equal(const system_monitor__msg__SystemInfo__Sequence * lhs, const system_monitor__msg__SystemInfo__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!system_monitor__msg__SystemInfo__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
system_monitor__msg__SystemInfo__Sequence__copy(
  const system_monitor__msg__SystemInfo__Sequence * input,
  system_monitor__msg__SystemInfo__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(system_monitor__msg__SystemInfo);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    system_monitor__msg__SystemInfo * data =
      (system_monitor__msg__SystemInfo *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!system_monitor__msg__SystemInfo__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          system_monitor__msg__SystemInfo__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!system_monitor__msg__SystemInfo__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
