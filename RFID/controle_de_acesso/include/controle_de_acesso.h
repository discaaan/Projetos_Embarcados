#ifndef CONTROLE_DE_ACESSO_H 
#define CONTROLE_DE_ACESSO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "pico/stdlib.h"
#include "pico/binary_info.h"

#include "hardware/pwm.h"
#include "hardware/i2c.h"
#include "hardware/pio.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"
#include "hardware/clocks.h"

#include "mfrc522.h"
#include "ssd1306.h"
#include "ws2818b.pio.h"

void setup_led_rgb();
void setup_leds(uint pin);
void set_led(uint index, uint8_t r, uint8_t g, uint8_t b);
void clear_leds();
void write_leds();
void setup_display();
void clear_display();
void setup_buzzer();
void play_buzzer(uint frequency, uint duration);
void setup_rfid();
bool debounce(struct repeating_timer *t);
void buttons(uint gpio, uint32_t events);
void setup_buttons();
void permitir_acesso();
void negar_acesso();
void aguardar();
void configurar(uint8_t r, uint8_t g, uint8_t b);
void setup();

int main();

#endif