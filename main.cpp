#include <pico/stdio_usb.h>
#include <pico/time.h>

#include <hardware/gpio.h>
#include <hardware/sync.h>

constexpr uint kLED = 15;
constexpr uint kButton = 13;

volatile bool g_button_down = false;
volatile bool g_toggle_requested = false;
volatile uint32_t g_last_press_ms = 0;

void gpio_callback(uint gpio, uint32_t ev) {
  if (gpio != kButton)
    return;

  auto now = to_ms_since_boot(get_absolute_time());

  if (now - g_last_press_ms < 50)
    return;

  g_last_press_ms = now;

  bool down = !gpio_get(kButton);

  if (down && !g_button_down) {
    g_button_down = true;
    g_toggle_requested = true;
  } else {
    g_button_down = false;
  }
}

void init_led() {
  gpio_init(kLED);
  gpio_set_dir(kLED, GPIO_OUT);
}

void init_button() {
  gpio_init(kButton);
  gpio_set_dir(kButton, GPIO_IN);
  gpio_pull_up(kButton);

  gpio_set_irq_enabled_with_callback(
      kButton, GPIO_IRQ_EDGE_FALL | GPIO_IRQ_EDGE_RISE, true, gpio_callback);
}

void toggle_led() { gpio_put(kLED, !gpio_get_out_level(kLED)); }

int main() {
  stdio_usb_init();
  init_led();
  init_button();

  while (1) {
    if (g_toggle_requested) {
      g_toggle_requested = false;
      toggle_led();
    }
    __wfi();
  }
}
