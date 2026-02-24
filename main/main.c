#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


#include "driver/uart.h"
#include "esp_log.h"
#include "esp_err.h"\

#include "signal_generator.h"


void app_main(void) {
    // init signal generator
    signal_generator_init(SIGNAL_GENERATOR_DEF_FREQ);
    
    // test loop
    while(true){
        signal_generatorset_duty_cycle(0, 100);
        signal_generatorset_duty_cycle(1, 100);
        signal_generatorset_duty_cycle(2, 100);
        vTaskDelay(pdMS_TO_TICKS(2000));

        signal_generatorset_duty_cycle(0, 50);
        signal_generatorset_duty_cycle(1, 50);
        signal_generatorset_duty_cycle(2, 50);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
