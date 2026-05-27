/**
 * @file main.c
 * 
 * @brief Implementação do FreeRTOS na BitDogLab para controle da cor do LED RGB.
 * 
 * @authors
 * - Diego Scandiuzzi Murrer (R.A. 206371)
 * - Vanderlei Toledo Júnior (R.A. 206631)
 * - Vinícius dos Santos Ribeiro (R.A. 206643)
 * 
 * @date 05/11/2025
 */

// Bibliotecas da Linguagem C.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Bibliotecas da Raspberry Pi Pico.
#include "pico/stdlib.h"
#include "pico/binary_info.h"
#include "hardware/i2c.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"

// Biblioteca do Display OLED.
#include "ssd1306.h"

// Bibliotecas do FreeRTOS.
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "event_groups.h"
#include "queue.h"

// Definição dos pinos dos LED RGB.
#define led_vermelho 13
#define led_verde 11
#define led_azul 12

// Definição dos pinos do display OLED.
#define i2c_sda 2
#define i2c_scl 3

// Definição do pino do botão.
#define button 10

// Estruturas para o display OLED.
struct render_area frame_area = {start_column : 0, end_column : ssd1306_width - 1, start_page : 0, end_page : ssd1306_n_pages - 1};
uint8_t ssd[ssd1306_buffer_length];

// Estruturas para o FreeRTOS.
SemaphoreHandle_t xMutex;
static EventGroupHandle_t signalEventGroup;
QueueHandle_t xQueue;

/**
 * @brief Função de configuração do LED RGB.
 */
void setup_led_rgb() {

    gpio_init(led_vermelho);
    gpio_init(led_verde);
    gpio_init(led_azul);

    gpio_set_dir(led_vermelho, GPIO_OUT);
    gpio_set_dir(led_verde, GPIO_OUT);
    gpio_set_dir(led_azul, GPIO_OUT);

    gpio_put(led_vermelho, 1);
    gpio_put(led_verde, 0);
    gpio_put(led_azul, 0);

}

/**
 * @brief Função de configuração do display OLED.
 */
void setup_display() {

    i2c_init(i2c1, ssd1306_i2c_clock * 1000);

    gpio_set_function(i2c_sda, GPIO_FUNC_I2C);
    gpio_set_function(i2c_scl, GPIO_FUNC_I2C);

    gpio_pull_up(i2c_sda);
    gpio_pull_up(i2c_scl);

    ssd1306_init();
    calculate_render_area_buffer_length(&frame_area);

    memset(ssd, 0, ssd1306_buffer_length);
    ssd1306_draw_string(ssd, 2, 2, "BOTAO OFF");
    ssd1306_draw_string(ssd, 2, 10, "VERMELHO");
    render_on_display(ssd, &frame_area);

}

/**
 * @brief Função de configuração do botão.
 */
void setup_button() {

    gpio_init(button);

    gpio_set_dir(button, GPIO_IN);

    gpio_pull_up(button);

}

/**
 * @brief Função de configuração geral.
 */
void setup() {

    stdio_init_all();

    setup_led_rgb();
    setup_display();
    setup_button();

}

/**
 * @brief Tarefa 1 do FreeRTOS: Monitoramento do botão.
 * 
 * Os bits 0, 1 e 2 do Event Group são utilizados para sinalizar a mudança de estado do botão.
 * Os bits 0 e 1 indicam que o botão foi pressionado.
 * O bit 2 indica que o botão foi solto.
 */
void task_1(void *pvParameters) {

    bool button_current_state = false;
    bool button_previous_state = false;

    while(1) {

        button_current_state = !(gpio_get(button));

        if(button_current_state != button_previous_state){

            button_previous_state = button_current_state;

            if(button_current_state == true){

                xEventGroupSetBits(signalEventGroup, 0x01);
                xEventGroupSetBits(signalEventGroup, 0x02);

            } else {

                xEventGroupSetBits(signalEventGroup, 0x04);

            }          

        }

        vTaskDelay(pdMS_TO_TICKS(50));

    }

}

/**
 * @brief Tarefa 2 do FreeRTOS: Controle da cor do LED RGB.
 * 
 * O bit 0 do Event Group é monitorado. A ativação dele determina a alteração do estado do LED RGB.
 * Em seguida, a cor do LED RGB é enviada para a Queue.
 */
void task_2(void *pvParameters) {

    uint led_state = 0;
    char color_msg[10];

    while(1) {

        xEventGroupWaitBits(signalEventGroup, 0x01, pdTRUE, pdFALSE, portMAX_DELAY);

        led_state += 1;

        if(led_state == 3) led_state = 0;

        switch(led_state) {

            case 0: // Vermelho

                gpio_put(led_vermelho, 1);
                gpio_put(led_verde, 0);
                gpio_put(led_azul, 0);

                strcpy(color_msg, "VERMELHO");

                if(xQueueSend(xQueue, &color_msg, pdMS_TO_TICKS(100)) == pdPASS) {};

                break;

            case 1: // Verde

                gpio_put(led_vermelho, 0);
                gpio_put(led_verde, 1);
                gpio_put(led_azul, 0);

                strcpy(color_msg, "VERDE   ");

                if(xQueueSend(xQueue, &color_msg, pdMS_TO_TICKS(100)) == pdPASS) {};

                break;

            case 2: // Azul

                gpio_put(led_vermelho, 0);
                gpio_put(led_verde, 0);
                gpio_put(led_azul, 1);

                strcpy(color_msg, "AZUL    ");

                if(xQueueSend(xQueue, &color_msg, pdMS_TO_TICKS(100)) == pdPASS) {};

                break;

            default:

                break;

        }

    }

}

/**
 * @brief Tarefa 3 do FreeRTOS: Exibição da mensagem do estado do botão no display OLED.
 * 
 * Os bits 1 e 2 do Event Group são monitorados. A ativação deles determina a mensagem no display OLED.
 * A ativação do bit 1 indica que o botão está pressionado ("BOTAO ON").
 * A ativação do bit 2 indica que o botão está solto ("BOTAO OFF").
 * O Mutex é utilizado para garantir o acesso exclusivo ao display OLED.
 */
void task_3(void *pvParameters) {

    char button_msg[11];

    while(1) {

        EventBits_t bitsEventGroup = xEventGroupWaitBits(signalEventGroup, 0x06, pdTRUE, pdFALSE, portMAX_DELAY);

        if((bitsEventGroup & 0x02) != 0) {

            strcpy(button_msg, "BOTAO ON ");

        } else if((bitsEventGroup & 0x04) != 0) {

            strcpy(button_msg, "BOTAO OFF");

        }

        if(xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {

            ssd1306_draw_string(ssd, 2, 2, button_msg);
            render_on_display(ssd, &frame_area);

            xSemaphoreGive(xMutex);

        }

    }

}

/**
 * @brief Tarefa 4 do FreeRTOS: Exibição da mensagem da cor do LED RGB no display OLED.
 * 
 * A cor do LED RGB é recebida da Queue e exibida na segunda linha do display OLED.
 * O Mutex é utilizado para garantir o acesso exclusivo ao display OLED.
 */
void task_4(void *pvParameters) {

    char color_msg[10];

    while(1) {

        if(xQueueReceive(xQueue, &color_msg, portMAX_DELAY) == pdPASS) {

            if(xSemaphoreTake(xMutex, portMAX_DELAY) == pdTRUE) {

                ssd1306_draw_string(ssd, 2, 10, color_msg);
                render_on_display(ssd, &frame_area);

                xSemaphoreGive(xMutex);

            }

        }

    }

}

/**
 * @brief Função principal.
 * 
 * O controle é transferido para o Scheduler do FreeRTOS após a configuração do sistema e criação das tarefas.
 */
int main() {

	setup();

    xMutex = xSemaphoreCreateMutex();
    signalEventGroup = xEventGroupCreate();
    xQueue = xQueueCreate(5, 10);

    xTaskCreate(task_1, "Task1", 256, NULL, 1, NULL);
    xTaskCreate(task_2, "Task2", 256, NULL, 1, NULL);
    xTaskCreate(task_3, "Task3", 256, NULL, 1, NULL);
    xTaskCreate(task_4, "Task4", 256, NULL, 1, NULL);

    vTaskStartScheduler();

    while(1){};

}