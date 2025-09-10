import esphome.codegen as cg
from esphome.components import binary_sensor
import esphome.config_validation as cv
from esphome.const import CONF_ID, DEVICE_CLASS_MOTION,ICON_MOTION_SENSOR

from .. import dfrobot_c4001_ns, c4001Component, CONF_C4001_ID

C4001BinarySensor = dfrobot_c4001_ns.class_(
    "C4001BinarySensor", binary_sensor.BinarySensor, cg.Component
)


CONF_MOTION_BIN = "exist_state"
CONFIG_SCHEMA = cv.All(
    cv.COMPONENT_SCHEMA.extend(
        {
            cv.GenerateID(): cv.declare_id(C4001BinarySensor),
            cv.GenerateID(CONF_C4001_ID): cv.use_id(c4001Component),
            cv.Optional(CONF_MOTION_BIN): binary_sensor.binary_sensor_schema(
                device_class=DEVICE_CLASS_MOTION,
                icon=ICON_MOTION_SENSOR,
            ),
        }
    ),
)


async def to_code(config):
    bin_component = await cg.get_variable(config[CONF_C4001_ID])
    
    c4001_binary_sensor = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(c4001_binary_sensor, config)
    cg.add(c4001_binary_sensor.set_parent(bin_component))
    
    if CONF_MOTION_BIN in config:
        sens = await binary_sensor.new_binary_sensor(config[CONF_MOTION_BIN])
        #await cg.register_parented(sens, config[CONF_C4001_ID])
        cg.add(sens.publish_state(False))
        cg.add(bin_component.set_exist_sensor(sens))