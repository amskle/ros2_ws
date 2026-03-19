# generated from rosidl_generator_py/resource/_idl.py.em
# with input from system_monitor:msg/SystemInfo.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_SystemInfo(type):
    """Metaclass of message 'SystemInfo'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('system_monitor')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'system_monitor.msg.SystemInfo')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__system_info
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__system_info
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__system_info
            cls._TYPE_SUPPORT = module.type_support_msg__msg__system_info
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__system_info

            from builtin_interfaces.msg import Time
            if Time.__class__._TYPE_SUPPORT is None:
                Time.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class SystemInfo(metaclass=Metaclass_SystemInfo):
    """Message class 'SystemInfo'."""

    __slots__ = [
        '_stamp',
        '_hostname',
        '_cpu_percent',
        '_mem_percent',
        '_mem_total_mb',
        '_mem_free_mb',
        '_net_recv_mb',
        '_net_sent_mb',
    ]

    _fields_and_field_types = {
        'stamp': 'builtin_interfaces/Time',
        'hostname': 'string',
        'cpu_percent': 'float',
        'mem_percent': 'float',
        'mem_total_mb': 'double',
        'mem_free_mb': 'double',
        'net_recv_mb': 'double',
        'net_sent_mb': 'double',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['builtin_interfaces', 'msg'], 'Time'),  # noqa: E501
        rosidl_parser.definition.UnboundedString(),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from builtin_interfaces.msg import Time
        self.stamp = kwargs.get('stamp', Time())
        self.hostname = kwargs.get('hostname', str())
        self.cpu_percent = kwargs.get('cpu_percent', float())
        self.mem_percent = kwargs.get('mem_percent', float())
        self.mem_total_mb = kwargs.get('mem_total_mb', float())
        self.mem_free_mb = kwargs.get('mem_free_mb', float())
        self.net_recv_mb = kwargs.get('net_recv_mb', float())
        self.net_sent_mb = kwargs.get('net_sent_mb', float())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.stamp != other.stamp:
            return False
        if self.hostname != other.hostname:
            return False
        if self.cpu_percent != other.cpu_percent:
            return False
        if self.mem_percent != other.mem_percent:
            return False
        if self.mem_total_mb != other.mem_total_mb:
            return False
        if self.mem_free_mb != other.mem_free_mb:
            return False
        if self.net_recv_mb != other.net_recv_mb:
            return False
        if self.net_sent_mb != other.net_sent_mb:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def stamp(self):
        """Message field 'stamp'."""
        return self._stamp

    @stamp.setter
    def stamp(self, value):
        if __debug__:
            from builtin_interfaces.msg import Time
            assert \
                isinstance(value, Time), \
                "The 'stamp' field must be a sub message of type 'Time'"
        self._stamp = value

    @builtins.property
    def hostname(self):
        """Message field 'hostname'."""
        return self._hostname

    @hostname.setter
    def hostname(self, value):
        if __debug__:
            assert \
                isinstance(value, str), \
                "The 'hostname' field must be of type 'str'"
        self._hostname = value

    @builtins.property
    def cpu_percent(self):
        """Message field 'cpu_percent'."""
        return self._cpu_percent

    @cpu_percent.setter
    def cpu_percent(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'cpu_percent' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'cpu_percent' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._cpu_percent = value

    @builtins.property
    def mem_percent(self):
        """Message field 'mem_percent'."""
        return self._mem_percent

    @mem_percent.setter
    def mem_percent(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'mem_percent' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'mem_percent' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._mem_percent = value

    @builtins.property
    def mem_total_mb(self):
        """Message field 'mem_total_mb'."""
        return self._mem_total_mb

    @mem_total_mb.setter
    def mem_total_mb(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'mem_total_mb' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'mem_total_mb' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._mem_total_mb = value

    @builtins.property
    def mem_free_mb(self):
        """Message field 'mem_free_mb'."""
        return self._mem_free_mb

    @mem_free_mb.setter
    def mem_free_mb(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'mem_free_mb' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'mem_free_mb' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._mem_free_mb = value

    @builtins.property
    def net_recv_mb(self):
        """Message field 'net_recv_mb'."""
        return self._net_recv_mb

    @net_recv_mb.setter
    def net_recv_mb(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'net_recv_mb' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'net_recv_mb' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._net_recv_mb = value

    @builtins.property
    def net_sent_mb(self):
        """Message field 'net_sent_mb'."""
        return self._net_sent_mb

    @net_sent_mb.setter
    def net_sent_mb(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'net_sent_mb' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'net_sent_mb' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._net_sent_mb = value
