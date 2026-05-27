// Bluetooth
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/uart.h"

// ADC
#include "hardware/gpio.h"
#include "hardware/adc.h"

// Bluetooth
#define UART_ID uart1
#define BAUD_RATE 9600
#define UART_TX_PIN 8
#define UART_RX_PIN 9

// Bluetooth
uint16_t result;

// ADC
char buffer[10];

int main() {

    // Both
    stdio_init_all();

    // Bluetooth
    uart_init(UART_ID, BAUD_RATE);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    // ADC
    adc_init();
    adc_gpio_init(28);
    adc_select_input(2);

    while(true) {

        // ADC
        result = adc_read();
        sprintf(buffer, "ADC: %d\n", result);

        // Bluetooth
        uart_puts(UART_ID, buffer);
        sleep_ms(1000);

    }

}