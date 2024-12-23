# generated from rosidl_generator_py/resource/_idl.py.em
# with input from rm_decision_interfaces:msg/RobotStatus.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_RobotStatus(type):
    """Metaclass of message 'RobotStatus'."""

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
            module = import_type_support('rm_decision_interfaces')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'rm_decision_interfaces.msg.RobotStatus')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__robot_status
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__robot_status
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__robot_status
            cls._TYPE_SUPPORT = module.type_support_msg__msg__robot_status
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__robot_status

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class RobotStatus(metaclass=Metaclass_RobotStatus):
    """Message class 'RobotStatus'."""

    __slots__ = [
        '_robot_id',
        '_current_hp',
        '_chassis_power',
        '_chassis_power_limit',
        '_shooter_barre1_heat_limit',
        '_shooter_17mm_1_barrel_heat',
        '_x',
        '_y',
        '_angle',
        '_team_color',
        '_is_attacked',
    ]

    _fields_and_field_types = {
        'robot_id': 'uint8',
        'current_hp': 'uint16',
        'chassis_power': 'double',
        'chassis_power_limit': 'uint16',
        'shooter_barre1_heat_limit': 'uint16',
        'shooter_17mm_1_barrel_heat': 'uint16',
        'x': 'double',
        'y': 'double',
        'angle': 'double',
        'team_color': 'boolean',
        'is_attacked': 'boolean',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.BasicType('uint8'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint16'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('double'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        self.robot_id = kwargs.get('robot_id', int())
        self.current_hp = kwargs.get('current_hp', int())
        self.chassis_power = kwargs.get('chassis_power', float())
        self.chassis_power_limit = kwargs.get('chassis_power_limit', int())
        self.shooter_barre1_heat_limit = kwargs.get('shooter_barre1_heat_limit', int())
        self.shooter_17mm_1_barrel_heat = kwargs.get('shooter_17mm_1_barrel_heat', int())
        self.x = kwargs.get('x', float())
        self.y = kwargs.get('y', float())
        self.angle = kwargs.get('angle', float())
        self.team_color = kwargs.get('team_color', bool())
        self.is_attacked = kwargs.get('is_attacked', bool())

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
        if self.robot_id != other.robot_id:
            return False
        if self.current_hp != other.current_hp:
            return False
        if self.chassis_power != other.chassis_power:
            return False
        if self.chassis_power_limit != other.chassis_power_limit:
            return False
        if self.shooter_barre1_heat_limit != other.shooter_barre1_heat_limit:
            return False
        if self.shooter_17mm_1_barrel_heat != other.shooter_17mm_1_barrel_heat:
            return False
        if self.x != other.x:
            return False
        if self.y != other.y:
            return False
        if self.angle != other.angle:
            return False
        if self.team_color != other.team_color:
            return False
        if self.is_attacked != other.is_attacked:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def robot_id(self):
        """Message field 'robot_id'."""
        return self._robot_id

    @robot_id.setter
    def robot_id(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'robot_id' field must be of type 'int'"
            assert value >= 0 and value < 256, \
                "The 'robot_id' field must be an unsigned integer in [0, 255]"
        self._robot_id = value

    @builtins.property
    def current_hp(self):
        """Message field 'current_hp'."""
        return self._current_hp

    @current_hp.setter
    def current_hp(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'current_hp' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'current_hp' field must be an unsigned integer in [0, 65535]"
        self._current_hp = value

    @builtins.property
    def chassis_power(self):
        """Message field 'chassis_power'."""
        return self._chassis_power

    @chassis_power.setter
    def chassis_power(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'chassis_power' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'chassis_power' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._chassis_power = value

    @builtins.property
    def chassis_power_limit(self):
        """Message field 'chassis_power_limit'."""
        return self._chassis_power_limit

    @chassis_power_limit.setter
    def chassis_power_limit(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'chassis_power_limit' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'chassis_power_limit' field must be an unsigned integer in [0, 65535]"
        self._chassis_power_limit = value

    @builtins.property
    def shooter_barre1_heat_limit(self):
        """Message field 'shooter_barre1_heat_limit'."""
        return self._shooter_barre1_heat_limit

    @shooter_barre1_heat_limit.setter
    def shooter_barre1_heat_limit(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'shooter_barre1_heat_limit' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'shooter_barre1_heat_limit' field must be an unsigned integer in [0, 65535]"
        self._shooter_barre1_heat_limit = value

    @builtins.property
    def shooter_17mm_1_barrel_heat(self):
        """Message field 'shooter_17mm_1_barrel_heat'."""
        return self._shooter_17mm_1_barrel_heat

    @shooter_17mm_1_barrel_heat.setter
    def shooter_17mm_1_barrel_heat(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'shooter_17mm_1_barrel_heat' field must be of type 'int'"
            assert value >= 0 and value < 65536, \
                "The 'shooter_17mm_1_barrel_heat' field must be an unsigned integer in [0, 65535]"
        self._shooter_17mm_1_barrel_heat = value

    @builtins.property
    def x(self):
        """Message field 'x'."""
        return self._x

    @x.setter
    def x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'x' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'x' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._x = value

    @builtins.property
    def y(self):
        """Message field 'y'."""
        return self._y

    @y.setter
    def y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'y' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'y' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._y = value

    @builtins.property
    def angle(self):
        """Message field 'angle'."""
        return self._angle

    @angle.setter
    def angle(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'angle' field must be of type 'float'"
            assert not (value < -1.7976931348623157e+308 or value > 1.7976931348623157e+308) or math.isinf(value), \
                "The 'angle' field must be a double in [-1.7976931348623157e+308, 1.7976931348623157e+308]"
        self._angle = value

    @builtins.property
    def team_color(self):
        """Message field 'team_color'."""
        return self._team_color

    @team_color.setter
    def team_color(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'team_color' field must be of type 'bool'"
        self._team_color = value

    @builtins.property
    def is_attacked(self):
        """Message field 'is_attacked'."""
        return self._is_attacked

    @is_attacked.setter
    def is_attacked(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'is_attacked' field must be of type 'bool'"
        self._is_attacked = value
