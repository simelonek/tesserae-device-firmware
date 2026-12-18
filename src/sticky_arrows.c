#include "buttons.h"

#ifdef TESSERAE_BOARD_SEEED_STICKY
#include "esp_log.h"
#include "sticky_debounce.h"
#include "esp_timer.h"
#include "freertos/queue.h"

/* A full paint blocks the UI task for about 1.6 s. Keep the ISR independent
 * of the manifest and display, which both live in external memory. */
static QueueHandle_t arrows;
static bool listening;

static void arrow_edge(void *arg)
{
    static int64_t last_edge[2];
    gpio_num_t pin = (gpio_num_t)(uintptr_t)arg;
    bool left = pin == BOARD_BTN_LEFT_PIN;
    bool down = gpio_get_level(pin) == BOARD_BUTTON_PRESSED_LEVEL;
    if (!sticky_arrow_press(&last_edge[left], esp_timer_get_time(), down)) return;
    button_id_t button = left ? BTN_LEFT : BTN_RIGHT;
    xQueueSendFromISR(arrows, &button, NULL);
}

void sticky_arrows_start(void)
{
    if (listening) return;
    buttons_poll_init();
    const gpio_num_t pins[] = { BOARD_BTN_LEFT_PIN, BOARD_BTN_RIGHT_PIN };
    esp_err_t err = gpio_install_isr_service(0);
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) goto fallback;
    arrows = xQueueCreate(32, sizeof(button_id_t));
    if (!arrows) goto fallback;
    for (int i = 0; i < 2; i++) {
        gpio_num_t pin = pins[i];
        if (gpio_set_intr_type(pin, GPIO_INTR_ANYEDGE) != ESP_OK ||
            gpio_isr_handler_add(pin, arrow_edge, (void *)(uintptr_t)pin) != ESP_OK) {
            for (int j = 0; j < i; j++) gpio_isr_handler_remove(pins[j]);
            vQueueDelete(arrows);
            arrows = NULL;
            goto fallback;
        }
    }
    listening = true;
    ESP_LOGI("buttons", "arrow interrupts enabled");
    return;

fallback:
    ESP_LOGW("buttons", "Arrow interrupts unavailable, using polling");
}

bool sticky_arrows_active(void) { return listening; }

button_id_t sticky_arrow_peek(void)
{
    button_id_t b;
    return listening && xQueuePeek(arrows, &b, 0) ? b : BTN_NONE;
}

button_id_t sticky_arrow_take(void)
{
    button_id_t b;
    return listening && xQueueReceive(arrows, &b, 0) ? b : BTN_NONE;
}
#endif
