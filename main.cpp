#include <pico/time.h>
#include <pico/stdio_usb.h>

#include <hardware/gpio.h>

constexpr uint kLED = 15;
constexpr uint kButton = 13;

void init_led() {
  gpio_init(kLED);
  gpio_set_dir(kLED, GPIO_OUT);
}

void init_button() {
  gpio_init(kButton);
  gpio_set_dir(kButton, GPIO_IN);
  gpio_pull_up(kButton);
}

bool button_has_value() {
  return gpio_get(kButton);
}

void toggle_led() {
  gpio_put(kLED, !gpio_get(kLED));
}

int main() {
  stdio_usb_init();
  init_led();
  init_button();

  while (1) {
    if (!button_has_value()) {
      sleep_ms(20);
      if (!button_has_value()) {
        toggle_led();
        while (!button_has_value()) {
          sleep_ms(20);
        }
      }
    }
  }
}
