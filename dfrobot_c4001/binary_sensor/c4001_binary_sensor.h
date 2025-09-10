#pragma once

#include "../dfrobot_c4001.h"
#include "esphome/components/binary_sensor/binary_sensor.h"

namespace esphome {
namespace dfrobot_c4001 {

class C4001BinarySensor : public Component, binary_sensor::BinarySensor {
 public:
  void set_parent(c4001Component *parent) { parent_ = parent; }

  void loop() override {
    static unsigned long last_time = 0;
    unsigned long now = millis();
    if (now - last_time >= 1000) {  // 每 1000ms 执行一次
      last_time = now;
  
      if (!parent_) return;
      parent_->publish_exist();
    }
  }

 protected:
  c4001Component *parent_{nullptr};
};

}  // namespace dfrobot_c4001
}  // namespace esphome
