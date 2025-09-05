# custom_components/dfrobot_c4001/__init__.py
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import uart
from esphome.const import CONF_ID

DEPENDENCIES = ["uart"]
MULTI_CONF = True
CODEOWNERS = ["@dfrobot.com"]

# C++ namespace ∫Õ÷˜¿‡
dfrobot_c4001_ns = cg.esphome_ns.namespace("dfrobot_c4001")
c4001Component = dfrobot_c4001_ns.class_("c4001Component", cg.Component, uart.UARTDevice)

# ≈‰÷√º¸
CONF_FOO = "foo"
CONF_BAR = "bar"
CONF_BAZ = "baz"
CONF_C4001_ID = "c4001_id"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(c4001Component),
        cv.Required(CONF_FOO): cv.boolean,
        cv.Optional(CONF_BAR): cv.string,
        cv.Optional(CONF_BAZ): cv.int_range(0, 255),
    }
).extend(uart.UART_DEVICE_SCHEMA).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await uart.register_uart_device(var, config)

    cg.add(var.set_foo(config[CONF_FOO]))
    if bar := config.get(CONF_BAR):
        cg.add(var.set_bar(bar))
    if baz := config.get(CONF_BAZ):
        cg.add(var.set_baz(baz))
