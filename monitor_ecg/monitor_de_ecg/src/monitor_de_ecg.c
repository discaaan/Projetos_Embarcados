/**
 * @file monitor_de_ecg.c
 * 
 * @brief Implementação de monitor de ECG com comunicação Bluetooth na BitDogLab.
 * 
 * As doenças cardiovasculares são a principal causa de morte no mundo. Muitas delas
 * são diagnosticadas a partir de exames cardiológicos simples que avaliam a saúde do
 * coração, como o eletrocardiograma (ECG), o ecocardiograma, o teste ergométrico, o
 * Holter e a MAPA. O ECG, em particular, é a reprodução gráfica da atividade elétrica
 * do coração. Os sinais elétricos são registrados por eletrodos conectados à superfície
 * do corpo, geralmente na região do tronco. O objetivo deste projeto é desenvolver um
 * monitor de ECG. A BitDogLab será responsável por coletar os dados com o módulo
 * AD8232 e enviá-los ao celular via Bluetooth.
 * 
 * @authors
 * - Diego Scandiuzzi Murrer (R.A. 206371)
 * - Vanderlei Toledo Júnior (R.A. 206631)
 * - Vinícius dos Santos Ribeiro (R.A. 206643)
 * 
 * @date 26/11/2025
 */

// Arquivo de cabeçalho do projeto, com bibliotecas e protótipos de funções.
#include <monitor_de_ecg.h>

/**
 * @brief Identificador da UART utilizada para comunicação Bluetooth.
 */
#define uart_ID uart1

/**
 * @brief Taxa de transmissão da UART (em bits/segundo).
 */
#define baud_rate 115200

/**
 * @brief GPIO do pino TX da UART (RX do módulo Bluetooth).
 */
#define uart_TX 8

/**
 * @brief GPIO do pino RX da UART (TX do módulo Bluetooth).
 */
#define uart_RX 9

/**
 * @brief GPIO do módulo AD8232.
 */
#define adc_gpio 27

/**
 * @brief Entrada do ADC associada a GPIO 27.
 */
#define adc_input 1

/**
 * @brief GPIO do LED vermelho do LED RGB.
 */
#define led_vermelho 13

/**
 * @brief GPIO do LED verde do LED RGB.
 * 
 */
#define led_verde 11

/**
 * @brief GPIO do LED azul do LED RGB.
 */
#define led_azul 12

/**
 * @brief GPIO da linha de dados (SDA) do protocolo de comunicação I2C do display OLED.
 */
#define i2c_sda 2

/**
 * @brief GPIO da linha de clock (SCL) do protocolo de comunicação I2C do display OLED.
 */
#define i2c_scl 3

/**
 * @brief GPIO do botão A.
 */
#define button_A 5

/**
 * @brief GPIO do botão B.
 */
#define button_B 6

/**
 * @brief GPIO do botão C.
 */
#define button_C 10

/**
 * @brief Flag que indica a disponibilidade de nova amostra do ADC.
 */
volatile bool flag_adc = false;

/**
 * @brief Variável que armazena a amostra do ADC.
 */
volatile uint16_t value_adc = 0;

/**
 * @brief Variável que armazena a média de 30 amostras do ADC.
 */
uint16_t result_adc = 0;

/**
 * @brief Variável que conta o número de amostras do ADC.
 */
uint8_t counter_adc = 0;

/**
 * @brief Buffer de dados para envio via Bluetooth.
 */
char buffer[4];

/**
 * @brief Estrutura da área de renderização do display OLED.
 */
struct render_area frame_area = {start_column : 0, end_column : ssd1306_width - 1, start_page : 0, end_page : ssd1306_n_pages - 1};

/**
 * @brief Buffer do display OLED.
 */
uint8_t ssd[ssd1306_buffer_length];

/**
 * @brief Flag que indica o estado do sistema (máquina de estados).
 */
uint8_t estado = 0;

/**
 * @brief Configura a UART para comunicação Bluetooth.
 * 
 * Esta função inicializa a UART 1 nas GPIOs 8 (TX) e 9 (RX), com taxa de
 * transmissão de 115200 bps.
 */
void setup_bluetooth() {

    uart_init(uart_ID, baud_rate);

    gpio_set_function(uart_TX, GPIO_FUNC_UART);
    gpio_set_function(uart_RX, GPIO_FUNC_UART);

}

/**
 * @brief Rotina de serviço de interrupção do ADC.
 * 
 * Quando uma nova amostra do ADC está disponível, a amostra é lida e a flag
 * de disponibilidade é setada.
 */
void isr_adc() {

    value_adc = adc_fifo_get();
    flag_adc = true;

}

/**
 * @brief Configura o ADC para leitura do sinal analógico do módulo AD8232.
 * 
 * Esta função inicializa o ADC, configurando a GPIO 27 como entrada analógica,
 * selecionando a entrada associada do ADC (ADC 1), configurando o divisor
 * de clock - de modo que o ADC opere a, aproximadamente, 1800 Hz -, e
 * habilitando a interrupção para novas amostras na FIFO do ADC.
 */
void setup_adc() {

    adc_init();
    adc_gpio_init(adc_gpio);
    adc_select_input(adc_input);
    adc_set_clkdiv(26666);

    adc_fifo_setup(true, false, 1, false, false);
    irq_set_exclusive_handler(ADC_IRQ_FIFO, isr_adc);
    irq_set_enabled(ADC_IRQ_FIFO, true);

    adc_irq_set_enabled(true);
    
    adc_run(true);

}

/**
 * @brief Configura o LED RGB.
 * 
 * Esta função inicializa as GPIOs 11 (verde), 12 (azul) e 13 (vermelho),
 * configurando-as como saída e atribuindo nível lógico baixo (LEDs desligados).
 */
void setup_led_rgb() {

    gpio_init(led_vermelho);
    gpio_init(led_verde);
    gpio_init(led_azul);

    gpio_set_dir(led_vermelho, GPIO_OUT);
    gpio_set_dir(led_verde, GPIO_OUT);
    gpio_set_dir(led_azul, GPIO_OUT);

    gpio_put(led_vermelho, false);
    gpio_put(led_verde, false);
    gpio_put(led_azul, false);

}

/**
 * @brief Define o estado dos LEDs do LED RGB.
 * 
 * Esta função recebe três parâmetros booleanos que indicam o estado
 * dos LEDs do LED RGB (vermelho, verde e azul, respectivamente).
 * 
 * @param r Estado do LED vermelho.
 * @param g Estado do LED verde.
 * @param b Estado do LED azul.
 */
void set_led_rgb(bool r, bool g, bool b) {

    gpio_put(led_vermelho, r);
    gpio_put(led_verde, g);
    gpio_put(led_azul, b);

}

/**
 * @brief Configura o display OLED.
 * 
 * Esta função inicializa as GPIOs 2 (SDA) e 3 (SCL) para a comunicação
 * serial (I2C) com o display OLED.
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
    render_on_display(ssd, &frame_area);

}

/**
 * @brief Configura os botões A, B e C.
 * 
 * Esta função inicializa as GPIOs 5 (botão A), 6 (botão B) e 10 (botão C),
 * configurando-as como entrada e habilitando os resistores de pull-up.
 */
void setup_button() {

    gpio_init(button_A);
    gpio_init(button_B);
    gpio_init(button_C);

    gpio_set_dir(button_A, GPIO_IN);
    gpio_set_dir(button_B, GPIO_IN);
    gpio_set_dir(button_C, GPIO_IN);

    gpio_pull_up(button_A);
    gpio_pull_up(button_B);
    gpio_pull_up(button_C);

}

/**
 * @brief Configura o sitema.
 * 
 * Esta função inicializa o sistema, invocando as funções de configuração
 * de todos os periféricos.
 */
void setup() {

    stdio_init_all();

    setup_bluetooth();
    setup_adc();
    setup_led_rgb();
    setup_display();
    setup_button();

}

/**
 * @brief Rotina de introdução do sistema.
 * 
 * Esta função exibe a mensagem de introdução "MONITOR DE ECG" três vezes
 * no display OLED, fazendo-a piscar com intervalo de 750 ms.
 */
void introduction() {

    for(int i = 0; i < 3; i++) {

        set_led_rgb(true, true, true);

        ssd1306_draw_string(ssd, 36, 24, "MONITOR");
        ssd1306_draw_string(ssd, 40, 40, "DE ECG");
        render_on_display(ssd, &frame_area);

        sleep_ms(750);

        set_led_rgb(false, false, false);

        memset(ssd, 0, ssd1306_buffer_length);
        render_on_display(ssd, &frame_area);

        sleep_ms(750);

    }

}

/**
 * @brief Configura o sistema e executa o laço principal (máquina de estados).
 * 
 * Esta função invoca, no início e uma única vez, a função de configuração e, depois, entra no laço
 * principal, onde está implementada a máquina de estados do sistema, cujos estados são:
 * 
 * - Estado 0: Espera. Aguarda o pressionamento dos botões A ou B.
 * - Estado 1: Transmissão para o celular. Envia os dados do ECG para o celular via Bluetooth.
 * - Estado 2: Transmissão para o computador. Envia os dados do ECG para o computador via Bluetooth.
 * 
 * @return Valor nulo que indica o fim da execução do programa.
 */
int main() {

    // Configura o sistema.
    setup();

    // Executa a rotina de introdução do sistema.
    introduction();

    while(true) {

        // Implementa a máquina de estados do sistema.
        switch(estado) {

            // Aguarda o pressionamento dos botões A ou B.
            case 0:
                
                // Fornece feedback visual do estado de espera (LED RGB e display OLED).
                set_led_rgb(true, true, true);

                ssd1306_draw_string(ssd, 18, 24, "A CELULAR");
                ssd1306_draw_string(ssd, 18, 40, "B COMPUTADOR");
                render_on_display(ssd, &frame_area);

                // Aguarda o pressionamento dos botões A ou B.
                while(true) {

                    // Se o botão A for pressionado, transita para o estado 1.
                    if (gpio_get(button_A) == 0) {

                        estado = 1;
                        break;

                    }

                    // Se o botão B for pressionado, transita para o estado 2.
                    if (gpio_get(button_B) == 0) {

                        estado = 2;
                        break;

                    }
                    
                }

                // Desliga o LED RGB e limpa o display OLED.
                set_led_rgb(false, false, false);

                memset(ssd, 0, ssd1306_buffer_length);
                render_on_display(ssd, &frame_area);

                break;

            // Transmite os dados do ECG para o celular via Bluetooth.
            case 1:

                // Fornece feedback visual do estado de transmissão (LED RGB e display OLED).
                set_led_rgb(true, false, false);

                ssd1306_draw_string(ssd, 40, 24, "VEJA O");
                ssd1306_draw_string(ssd, 36, 40, "CELULAR");
                render_on_display(ssd, &frame_area);

                // Reseta as variáveis de média móvel do ADC.
                result_adc = 0;
                counter_adc = 0;

                // Aguarda o pressionamento do botão C para encerrar a transmissão.
                while(gpio_get(button_C) == 1) {

                    // Se uma nova amostra do ADC estiver disponível, salva-a para o cálculo da média de 30 amostras.
                    if (flag_adc == true) {

                        result_adc += value_adc/4;
                        counter_adc += 1;

                        flag_adc = false;

                    }

                    // Após 30 amostras, calcula a média e envia o valor via Bluetooth.
                    if (counter_adc >= 30) {
                        
                        result_adc = result_adc/30;

                        // Envia o valor com o prefixo 'E', por exigência do aplicativo do celular.
                        sprintf(buffer, "E%d\n", result_adc);
                        uart_puts(uart_ID, buffer);

                        result_adc = 0;
                        counter_adc = 0;

                    }

                }

                // Retorna ao estado de espera.
                estado = 0;

                // Desliga o LED RGB e limpa o display OLED.
                set_led_rgb(false, false, false);

                memset(ssd, 0, ssd1306_buffer_length);
                render_on_display(ssd, &frame_area);

                break;

            // Transmite os dados do ECG para o computador via Bluetooth.
            case 2:

                // Fornece feedback visual do estado de transmissão (LED RGB e display OLED).
                set_led_rgb(true, false, false);

                ssd1306_draw_string(ssd, 40, 24, "VEJA O");
                ssd1306_draw_string(ssd, 24, 40, "COMPUTADOR");
                render_on_display(ssd, &frame_area);

                // Reseta as variáveis da média móvel do ADC.
                result_adc = 0;
                counter_adc = 0;

                // Aguarda o pressionamento do botão C para encerrar a transmissão.
                while(gpio_get(button_C) == 1) {

                    // Se uma nova amostra do ADC estiver disponível, salva-a para o cálculo da média de 30 amostras.
                    if (flag_adc == true) {

                        result_adc += value_adc/4;
                        counter_adc += 1;

                        flag_adc = false;

                    }

                    // Após 30 amostras, calcula a média e envia o valor via Bluetooth.
                    if (counter_adc >= 30) {
                        
                        result_adc = result_adc/30;

                        // Envia o valor sem caracteres adicionais, por exigência da rotina de leitura do computador.
                        sprintf(buffer, "%d\n", result_adc);
                        uart_puts(uart_ID, buffer);

                        result_adc = 0;
                        counter_adc = 0;

                    }

                }

                // Retorna ao estado de espera.
                estado = 0;

                // Desliga o LED RGB e limpa o display OLED.
                set_led_rgb(false, false, false);

                memset(ssd, 0, ssd1306_buffer_length);
                render_on_display(ssd, &frame_area);

                break;

            // Retorna ao estado de espera (em caso de estado inválido).
            default:
                
                estado = 0;

                break;

        }

    }

}