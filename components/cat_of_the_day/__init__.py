"""Cat of the Day: the ESPHome side. The id, version, memory and texts come from the manifest and translations/."""
import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import smart_display
from esphome.const import CONF_ID

DEPENDENCIES = ["smart_display"]

cat_ns = cg.esphome_ns.namespace("cat_of_the_day")
CatOfTheDay = cat_ns.class_("CatOfTheDay", cg.Component)

CONFIG_SCHEMA = cv.Schema({cv.GenerateID(): cv.declare_id(CatOfTheDay)}).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await smart_display.register_plugin(var, __file__)
