#include "esp_event.h"
#include "driver/gpio.h"
#include "hal/gpio_types.h"
#include "os.h"
#include "stdio.h"
#include <stdbool.h>
#include <stdint.h>

#define SEGMENT_A GPIO_NUM_33
#define SEGMENT_B GPIO_NUM_21
#define SEGMENT_C GPIO_NUM_14
#define SEGMENT_D GPIO_NUM_27
#define SEGMENT_E GPIO_NUM_26
#define SEGMENT_F GPIO_NUM_25
#define SEGMENT_G GPIO_NUM_12

#define CATHODE_1 GPIO_NUM_22
#define CATHODE_2 GPIO_NUM_23

#define BUTTON_A GPIO_NUM_36
#define BUTTON_B GPIO_NUM_39
#define BUTTON_C GPIO_NUM_34

uint8_t digits[][7] = {
	{1,1,1,1,1,1,0},
	{0,1,1,0,0,0,0},
	{1,1,0,1,1,0,1},
	{1,1,1,1,0,0,1},
	{0,1,1,0,0,1,1},
	{1,0,1,1,0,1,1},
	{1,0,1,1,1,1,1},
	{1,1,1,0,0,0,0},
	{1,1,1,1,1,1,1},
	{1,1,1,1,0,1,1},
};

void turn_off_display()
{
	gpio_set_level(CATHODE_1, 1);
	gpio_set_level(CATHODE_2, 1);
}

void show_digit(uint8_t number)
{
	gpio_set_level(SEGMENT_A, digits[number][0]);
	gpio_set_level(SEGMENT_B, digits[number][1]);
	gpio_set_level(SEGMENT_C, digits[number][2]);
	gpio_set_level(SEGMENT_D, digits[number][3]);
	gpio_set_level(SEGMENT_E, digits[number][4]);
	gpio_set_level(SEGMENT_F, digits[number][5]);
	gpio_set_level(SEGMENT_G, digits[number][6]);
}

void setup_pins()
{
    gpio_config_t io_conf;

    io_conf.pin_bit_mask = (1ULL << SEGMENT_A) | (1ULL << SEGMENT_B) | (1ULL << SEGMENT_C) |
                           (1ULL << SEGMENT_D) | (1ULL << SEGMENT_E) | (1ULL << SEGMENT_F) |
                           (1ULL << SEGMENT_G) | (1ULL << CATHODE_1) | (1ULL << CATHODE_2);
    io_conf.mode = GPIO_MODE_OUTPUT;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    io_conf.intr_type = GPIO_INTR_DISABLE;
    gpio_config(&io_conf);

    io_conf.pin_bit_mask = (1ULL << BUTTON_A) | (1ULL << BUTTON_B) | (1ULL << BUTTON_C);
    io_conf.mode = GPIO_MODE_INPUT;
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
    io_conf.intr_type = GPIO_INTR_DISABLE;
    gpio_config(&io_conf);
}

void multiplex_display(uint8_t *cathode, int count)
{
    uint8_t tens = count / 10;
    uint8_t units = count % 10;

    turn_off_display();

    switch (*cathode)
    {
        case 0:
            gpio_set_level(CATHODE_1, 0);
            show_digit(units);
            break;

        case 1:
            gpio_set_level(CATHODE_2, 0);
            show_digit(tens);
            break;
    }

    *cathode ^= 1;
}


// LAB 2 DE SISTEMAS EMBEBIDOS: STOPWATCH
void app_main(void)
{
	uint8_t cathodes = 0;
	int count, accum_delay;
	bool pause = true;
	int previus_button_a, previus_button_b, previus_button_c;
	int current_button_a, current_button_b, current_button_c;
	bool up_direction;
	up_direction = true;
	previus_button_a = gpio_get_level(BUTTON_A);
	previus_button_b = gpio_get_level(BUTTON_B);
	previus_button_c = gpio_get_level(BUTTON_C);
	count = 0;
	accum_delay = 0;
    setup_pins();
    while (true) 
    {
	    multiplex_display(&cathodes, count);
	    
	    current_button_a = gpio_get_level(BUTTON_A);
	    current_button_b = gpio_get_level(BUTTON_B);
	    current_button_c = gpio_get_level(BUTTON_C);
	    
	    if (up_direction){
			if (current_button_a == 1 && previus_button_a == 0) {
				pause = !pause;
			} else if (pause && (current_button_b == 1 && previus_button_b == 0)) {
				pause = false;
				up_direction = false;
			} else if (pause && (current_button_c == 1 && previus_button_c == 0)) {
				count = 0;
			}
		} else {
			if (current_button_b == 1 && previus_button_b == 0)
			{
				pause = !pause;
			} else if (pause && (current_button_a == 1 && previus_button_a == 0)) {
				pause = false;
				up_direction = true;
			} else if (pause && (current_button_c == 1 && previus_button_c == 0)) {
				count = 99;
			}
		}
		
		previus_button_a = current_button_a;
		previus_button_b = current_button_b;
		previus_button_c = current_button_c;
		
	    if (!pause) {
			if (accum_delay >= 50) {
				accum_delay = 0;
				if (up_direction) {
					if (count < 99) {
						count++;
					} else {
						pause = true;
					}
				} else {
					if (count > 0) {
						count--;
					} else {
						pause = true;
					}
				}
			} else {
				accum_delay++;
			}			
		}
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

