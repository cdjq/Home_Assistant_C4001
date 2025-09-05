#pragma once

#include "esphome/core/component.h"
#include "esphome/components/uart/uart.h"
#include <string>

#ifdef USE_TEXT_SENSOR
#include "esphome/components/text_sensor/text_sensor.h"
#endif
#ifdef USE_SELECT
#include "esphome/components/select/select.h"
#endif
#ifdef USE_NUMBER
#include "esphome/components/number/number.h"
#endif
#ifdef USE_BUTTON
#include "esphome/components/button/button.h"
#endif
#ifdef USE_SWITCH
#include "esphome/components/switch/switch.h"
#endif

namespace esphome {
namespace dfrobot_c4001 {

class c4001Component : public Component, public uart::UARTDevice {
 public:
  explicit c4001Component(uart::UARTComponent *parent = nullptr) : uart::UARTDevice(parent) {}

  void setup() override;
  void loop() override;

  // 最小/最大检测距离接口
  void set_min_range(float value);
  void set_max_range(float value);
  void set_trig_range(float value);  // 修改方法名对应 trig_range

  float get_min_range() const { return min_range_; }
  float get_max_range() const { return max_range_; }
  float get_trig_range() const { return trig_range_; }

  // 灵敏度接口
  void set_keep_sensitivity(int value);
  void set_trig_sensitivity(int value);  // 修改方法名对应 trig_sensitivity

  int get_keep_sensitivity() const { return keep_sensitivity_; }
  int get_trig_sensitivity() const { return trig_sensitivity_; }

  // 延时接口
  void set_confirm_delay(float value);
  void set_disappear_delay(float value);

  float get_confirm_delay() const { return confirm_delay_; }
  float get_disappear_delay() const { return disappear_delay_; }

  // 阈值系数接口
  void set_threshold_factor(float value);
  float get_threshold_factor() const { return threshold_factor_; }

  void set_operating_mode(const std::string &state);
  
  // 额外示例接口（可保留/删除）
  void set_foo(bool foo) { foo_ = foo; }
  void set_bar(const std::string &bar) { bar_ = bar; }
  void set_baz(int baz) { baz_ = baz; }
  // 设置微动开关状态的方法
  void set_micro_switch_state(bool state);
  
#ifdef USE_SWITCH
  // 设置开关实例的方法
  void set_motion_switch(switch_::Switch *sw) { motion_switch_ = sw; }
#endif

#ifdef USE_NUMBER
  void set_min_range_number(number::Number *number) { this->min_range_number_ = number; };
  void set_max_range_number(number::Number *number) { this->max_range_number_ = number; };
#endif

#ifdef USE_SELECT
  void set_operating_mode_select(select::Select *selector) { this->operating_selector_ = selector; };
#endif

 protected:

#ifdef USE_SWITCH
  switch_::Switch *motion_switch_{nullptr};
#endif

#ifdef USE_NUMBER
  number::Number *min_range_number_{nullptr};
  number::Number *max_range_number_{nullptr};
#endif

#ifdef USE_SELECT
  select::Select *operating_selector_{nullptr};
#endif

  // 原有成员变量
  bool foo_{false};
  std::string bar_;
  int baz_{0};

  // 检测距离
  float min_range_{0.6};    // 默认最小检测距离
  float max_range_{6.0};   // 默认最大检测距离
  float trig_range_{6.0};   // 默认触发距离

  // 灵敏度
  int keep_sensitivity_{7};   // 默认维持灵敏度
  int trig_sensitivity_{7};   // 默认触发灵敏度

  // 延时
  float confirm_delay_{1.0};   // 默认确认延时，单位秒
  float disappear_delay_{15.0}; // 默认消失延时，单位秒

  // 阈值系数
  float threshold_factor_{5.0}; // 默认阈值系数，无单位
};

}  // namespace dfrobot_c4001
}  // namespace esphome
