#ifndef MONITOR_DE_ECG_H
#define MONITOR_DE_ECG_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "hardware/uart.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/i2c.h"
#include "hardware/irq.h"

#include "ssd1306.h"

void setup_bluetooth();
void isr_adc();
void setup_adc();
void setup_led_rgb();
void set_led_rgb(bool r, bool g, bool b);
void setup_display();
void setup_button();
void setup();
void introduction();

int main();

#endif