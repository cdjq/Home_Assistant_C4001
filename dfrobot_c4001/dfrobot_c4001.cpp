#include "dfrobot_c4001.h" 
#include "esphome/core/log.h"

namespace esphome {
namespace dfrobot_c4001 {

static const char *TAG = "dfrobot_c4001";

void c4001Component::setup() {
  // 可以在这里做初始化
}

void c4001Component::loop() {
  // 可在此处做周期性任务
}

// 设置最小/最大检测距离
void c4001Component::set_min_range(float value) {
  if (value > max_range_) {
    ESP_LOGW(TAG, "Min range %.1f is greater than current max range %.1f, ignoring", value, max_range_);
    return;
  }
  min_range_ = value;
  ESP_LOGD(TAG, "Min range set to %.1f", value);
}

void c4001Component::set_max_range(float value) {
  if (value < min_range_) {
    ESP_LOGW(TAG, "Max range %.1f is less than current min range %.1f, ignoring", value, min_range_);
    return;
  }
  max_range_ = value;
  ESP_LOGD(TAG, "Max range set to %.1f", value);
}

void c4001Component::set_trig_range(float value) {
  trig_range_ = value;
  ESP_LOGD(TAG, "Trig range set to %.1f", value);
}

// 设置维持灵敏度
void c4001Component::set_keep_sensitivity(int value) {
  keep_sensitivity_ = value;
  ESP_LOGD(TAG, "Keep sensitivity set to %d", value);
}

// 设置触发灵敏度
void c4001Component::set_trig_sensitivity(int value) {
  trig_sensitivity_ = value;
  ESP_LOGD(TAG, "Trig sensitivity set to %d", value);
}

// 设置确认延时（单位：秒）
void c4001Component::set_confirm_delay(float value) {
  confirm_delay_ = value;
  ESP_LOGD(TAG, "Confirm delay set to %.1f s", value);
}

// 设置消失延时（单位：秒）
void c4001Component::set_disappear_delay(float value) {
  disappear_delay_ = value;
  ESP_LOGD(TAG, "Disappear delay set to %.1f s", value);
}

// 设置阈值系数
void c4001Component::set_threshold_factor(float value) {
  threshold_factor_ = value;
  ESP_LOGD(TAG, "Threshold factor set to %.1f", value);
}

void c4001Component::set_operating_mode(const std::string &state) {
  ESP_LOGD(TAG, "set_operating_mode\r\n");
}


void c4001Component::set_micro_switch_state(bool state) {
  // 这里实现控制硬件的逻辑
  ESP_LOGD("dfrobot_c4001", "Setting micro switch to %s", state ? "ON" : "OFF");
  
}


}  // namespace dfrobot_c4001
}  // namespace esphome
