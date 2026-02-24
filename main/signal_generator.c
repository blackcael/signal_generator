#include "signal_generator.h"


#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/ledc.h"
#include "esp_log.h"
#include "esp_err.h"

#define DUTY_CHAN_0 100
#define DUTY_CHAN_1 100
#define DUTY_CHAN_2 100


#define PWM_TIMER       LEDC_TIMER_0
#define PWM_MODE        LEDC_HIGH_SPEED_MODE
#define PWM_RES         LEDC_TIMER_10_BIT      // duty 0..1023

static uint32_t g_freq_hz = SIGNAL_GENERATOR_DEF_FREQ;
static uint32_t g_duty[3] = {0, 0, 0}; // 0..(2^PWM_RES - 1)

static const int chan_gpio[3] = {25, 26, 27};
static const ledc_channel_t chan_id[3] = {LEDC_CHANNEL_0, LEDC_CHANNEL_1, LEDC_CHANNEL_2};

static const char *TAG = "pwm_serial";


// HELPER FUNCTIONS

static uint32_t duty_from_percent(float pct) {
    if (pct < 0.0f) pct = 0.0f;
    if (pct > 100.0f) pct = 100.0f;
    const uint32_t max_duty = (1U << PWM_RES) - 1U;
    return (uint32_t)((pct / 100.0f) * (float)max_duty + 0.5f);
}

static float percent_from_duty(uint32_t duty) {
    const uint32_t max_duty = (1U << PWM_RES) - 1U;
    return 100.0f * (float)duty / (float)max_duty;
}

static esp_err_t pwm_apply_duty(int ch, uint32_t duty) {
    if (ch < 0 || ch > 2) return ESP_ERR_INVALID_ARG;
    g_duty[ch] = duty;

    ESP_ERROR_CHECK(ledc_set_duty(PWM_MODE, chan_id[ch], duty));
    ESP_ERROR_CHECK(ledc_update_duty(PWM_MODE, chan_id[ch]));
    return ESP_OK;
}

static esp_err_t pwm_set_frequency(uint32_t freq_hz) {
    if (freq_hz < 1 || freq_hz > 40000000) return ESP_ERR_INVALID_ARG;

    // ledc_set_freq returns actual frequency (may quantize slightly)
    uint32_t actual = ledc_set_freq(PWM_MODE, PWM_TIMER, freq_hz);
    g_freq_hz = actual;
    return ESP_OK;
}

static void pwm_init(void) {
    // Timer
    ledc_timer_config_t timer = {
        .speed_mode       = PWM_MODE,
        .duty_resolution  = PWM_RES,
        .timer_num        = PWM_TIMER,
        .freq_hz          = g_freq_hz,
        .clk_cfg          = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer));

    // Channels
    for (int i = 0; i < 3; i++) {
        ledc_channel_config_t ch = {
            .gpio_num       = chan_gpio[i],
            .speed_mode     = PWM_MODE,
            .channel        = chan_id[i],
            .intr_type      = LEDC_INTR_DISABLE,
            .timer_sel      = PWM_TIMER,
            .duty           = g_duty[i],
            .hpoint         = 0,
        };
        ESP_ERROR_CHECK(ledc_channel_config(&ch));
    }

    ESP_LOGI(TAG, "PWM init: freq=%u Hz, res=%u-bit", (unsigned)g_freq_hz, (unsigned)PWM_RES);
}

// IMPLEMENTATIONS

 void signal_generator_init(int def_freq){
    // init harware pins
    pwm_init();
    pwm_set_frequency(def_freq);
    // set dutys
    pwm_apply_duty(0 ,DUTY_CHAN_0);
    pwm_apply_duty(1, DUTY_CHAN_1);
    pwm_apply_duty(2, DUTY_CHAN_2);
}

 void signal_generatorset_duty_cycle(int channel, uint32_t duty_cycle){
    if (channel == 0 || channel == 1 || channel == 2){
        pwm_apply_duty(channel, duty_from_percent(duty_cycle));
        ESP_LOGI(TAG, "PWM duty cycle channel %d, set: %u", channel, duty_cycle);
    } else{
        ESP_LOGI(TAG, "WARNING: %d is an invalid channel", channel);
    }
 }




