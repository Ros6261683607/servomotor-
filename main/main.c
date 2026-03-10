#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/ledc.h"

#define IR_PIN     35    // IR sensor
#define SERVO_PIN  26    // Servo motor
#define LED_PIN    32    // LED (working!)
#define BUZZER_PIN 25    // Buzzer

void app_main(void)
{
    // ALL PINS SETUP
    gpio_set_direction(IR_PIN, GPIO_MODE_INPUT);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(BUZZER_PIN, GPIO_MODE_OUTPUT);
    
    // Initial OFF
    gpio_set_level(LED_PIN, 0);
    gpio_set_level(BUZZER_PIN, 0);
    
    // SERVO PWM SETUP
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_13_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = 50,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&timer);
    
    ledc_channel_config_t channel = {
        .gpio_num = SERVO_PIN,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 45,  // Start CLOSED
        .hpoint = 0
    };
    ledc_channel_config(&channel);

    while(1)
    {
        // IR SENSOR CHECK
        if(gpio_get_level((gpio_num_t)IR_PIN) == 1)
        {
            printf("👤 PERSON DETECTED!\n");
            
            // 1. SERVO OPEN (90°)
            ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 95);
            ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
            
            // 2. BUZZER ON
            gpio_set_level((gpio_num_t)BUZZER_PIN, 1);
            
            // 3. LED BLINK (5 times fast)
            for(int i = 0; i < 5; i++)
            {
                gpio_set_level((gpio_num_t)LED_PIN, 1);
                vTaskDelay(200 / portTICK_PERIOD_MS);
                gpio_set_level((gpio_num_t)LED_PIN, 0);
                vTaskDelay(200 / portTICK_PERIOD_MS);
            }
            
            // BUZZER OFF
            gpio_set_level((gpio_num_t)BUZZER_PIN, 0);
            
            // SERVO CLOSE
            ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, 45);
            ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
            
            printf("✅ ALL ACTIONS COMPLETE\n");
        }
        
        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}
