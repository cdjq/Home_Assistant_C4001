#pragma once

#include "../dfrobot_c4001.h"
#include "esphome/components/sensor/sensor.h"
#include <cmath>


namespace esphome {
namespace dfrobot_c4001 {
static const char *const TAG = "dfrobot_c4001.select";
class C4001Sensor : public Component {


 public:
  void set_parent(c4001Component *parent) { parent_ = parent; }

  void loop() override {
    static unsigned long last_time = 0;
    unsigned long now = millis();
    if (now - last_time >= 1000) {
      last_time = now;
  
      if (!parent_) return;
      parent_->publish_speed();
      parent_->publish_distance();
    }
  }

 protected:
  c4001Component *parent_{nullptr};


};

}  // namespace dfrobot_c4001
}  // namespace esphome