
/**
 * @file controle_de_acesso.c
 * 
 * @brief Implementação de um sistema de controle de acesso físico com autenticação via cartão RFID.
 * 
 * O controle de acesso a ambientes físicos restritos, como propriedades, setores, salas ou móveis,
 * é uma preocupação constante em todos os lugares. Os métodos de autenticação mais comuns são aqueles
 * baseados em recursos humanos (recepcionistas e guardas) e mecânicos (chaves físicas). Com o avanço
 * da tecnologia, soluções baseadas em recursos eletrônicos (cartões de proximidade e biometria) ganharam
 * popularidade pela confiabilidade. O objetivo deste projeto é desenvolver um sistema de controle de
 * acesso físico com autenticação via cartão de proximidade (RFID). Mediante a apresentação do cartão,
 * o sistema liberará o acesso com indicação visual e sonora.
 * 
 * @authors
 * - Diego Scandiuzzi Murrer (R.A. 206371)
 * - Vanderlei Toledo Júnior (R.A. 206631)
 * - Vinícius dos Santos Ribeiro (R.A. 206643)
 * 
 * @date 2025/09/24
 */

// Arquivo de cabeçalho do projeto, que contém as bibliotecas e os protótipos das funções.
#include "controle_de_acesso.h"

/**
 * @brief GPIO do LED vermelho do LED RGB.
 */
#define led_vermelho 13

/**
 * @brief GPIO do LED verde do LED RGB.
 */
#define led_verde 11

/**
 * @brief GPIO do LED azul do LED RGB.
 */
#define led_azul 12

/**
 * @brief GPIO da matriz de LEDs.
 */
#define pin_leds 7

/**
 * @brief Número de LEDs da matriz de LEDs.
 */
#define num_leds 25

/**
 * @brief GPIO da linha de dados (SDA) do protocolo de comunicação I2C do display OLED.
 */
#define i2c_sda 2

/**
 * @brief GPIO da linha de clock (SCL) do protocolo de comunicação I2C do display OLED.
 */
#define i2c_scl 3

/**
 * @brief GPIO do buzzer.
 */
#define buzzer 21

/**
 * @brief Número de TAGs suportadas pelo sistema.
 */
#define n_tags 100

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
 * @brief Tempo de feedback.
 */
#define delay 2000

/**
 * @brief Estrutura do pixel da matriz de LEDs.
 */
typedef struct pixel { uint8_t R, G, B; } pixel;

/**
 * @brief Estrutura da matriz de LEDs.
 */
typedef pixel matriz;

/**
 * @brief Matriz de LEDs.
 * 
 * Neste caso, são 25 LEDs, cujos índices variam de 0 a 24.
 */
matriz leds[num_leds];

/**
 * @brief Máquina de estados responsável por controlar a matriz de LEDs (via GPIO).
 * 
 * É um recurso de hardware do microcontrolador.
 */
PIO leds_pio;

/**
 * @brief Número inteiro que indica a máquina de estados disponível para a matriz de LEDs.
 */
uint sm;

/**
 * @brief Número inteiro que indica a posição de memória em que está o programa (.pio) da máquina de estados.
 */
uint offset;

/**
 * @brief Estrutura da área de renderização do display OLED.
 */
struct render_area frame_area = { start_column : 0, end_column : ssd1306_width - 1, start_page : 0, end_page : ssd1306_n_pages - 1 };

/**
 * @brief Buffer do display OLED.
 */
uint8_t ssd[ssd1306_buffer_length];

/**
 * @brief Número inteiro que auxilia a escrita dos caracteres da mensagem no display OLED.
 */
uint k = 0;

/**
 * @brief Mensagem "ACESSO LIBERADO" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_1[] = {
    " ",
    " ",
    " ",
    "    ACESSO",
    " ",
    "   LIBERADO"};

/**
 * @brief Mensagem "ACESSO NEGADO" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_2[] = {
    " ",
    " ",
    " ",
    "    ACESSO",
    " ",
    "    NEGADO"};

/**
 * @brief Mensagem "APROXIME O CARTÃO" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_3[] = {
    " ",
    " ",
    " ",
    "   APROXIME",
    " ",
    "   O CARTAO"};

/**
 * @brief Mensagem "APROXIME O CARTÃO MESTRE" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_4[] = {
    " ",
    " ",
    "   APROXIME",
    " ",
    "   O CARTAO",
    " ",
    "    MESTRE"};

/**
 * @brief Mensagem "A -> EXCLUIR / B -> CADASTRAR / C -> VOLTAR" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_5[] = {
    " ",
    " ",
    "  A  EXCLUIR",
    " ",
    "  B  CADASTRAR",
    " ",
    "  C  VOLTAR"};

/**
 * @brief Mensagem "CARTÃO CADASTRADO" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_6[] = {
    " ",
    " ",
    " ",
    "    CARTAO",
    " ",
    "  CADASTRADO"};

/**
 * @brief Mensagem "CARTÃO EXCLUÍDO" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_7[] = {
    " ",
    " ",
    " ",
    "    CARTAO",
    " ",
    "   EXCLUIDO"};

/**
 * @brief Mensagem "CARTÃO JÁ CADASTRADO" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_8[] = {
    " ",
    " ",
    " ",
    "    CARTAO",
    " ",
    " JA CADASTRADO"};

/**
 * @brief Mensagem "CARTÃO JÁ EXCLUÍDO" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_9[] = {
    " ",
    " ",
    " ",
    "    CARTAO",
    " ",
    "  JA EXCLUIDO"};

/**
 * @brief Mensagem "CARTÃO MESTRE" para o display OLED.
 * 
 * Os espaços em branco da mensagem são responsáveis por deslocar o texto para o centro do display OLED.
 */
char *msg_10[] = {
    " ",
    " ",
    " ",
    "    CARTAO",
    " ",
    "    MESTRE"};

/**
 * @brief Objeto do módulo RFID.
 */
MFRC522Ptr_t mfrc;

/**
 * @brief Arranjo que armazena até 100 UIDs de 4 bytes (TAGs cadastradas).
 * 
 * A TAG mestre é, por padrão, uma TAG cadastrada.
 */
uint8_t tags[n_tags][4] = {{0xEE, 0xAF, 0x71, 0x85}};

/**
 * @brief Arranjo que armazena o UID de 4 bytes da TAG mestre.
 */
uint8_t adm[4] = {0xEE, 0xAF, 0x71, 0x85};

/**
 * @brief Arranjo de 4 bytes nulos utilizado para a comparação dos UIDs.
 */
uint8_t tag_0[4] = {0x00, 0x00, 0x00, 0x00};

/**
 * @brief Arranjo de 4 bytes livres utilizado para a comparação dos UIDs.
 */
uint8_t tag[4];

/**
 * @brief Flag que auxilia a comparação dos UIDs.
 */
uint flag = 0;

/**
 * @brief Flag que indica se o botão A foi (TRUE) ou não (FALSE) pressionado.
 */
volatile bool flag_button_A = false;

/**
 * @brief Flag que indica se o botão B foi (TRUE) ou não (FALSE) pressionado.
 */
volatile bool flag_button_B = false;

/**
 * @brief Flag que indica se o botão C foi (TRUE) ou não (FALSE) pressionado.
 */
volatile bool flag_button_C = false;

/**
 * @brief Temporizador que contabiliza 50 ms para o debounce dos botões.
 */
struct repeating_timer timer;

/**
 * @brief Flag que indica qual botão (A, B ou C) foi pressionado.
 */
volatile uint button = 0;

/**
 * @brief Flag que indica o estado do sistema (máquina de estados).
 */
uint estado = 0;

/**
 * @brief Configura as GPIOs do LED RGB.
 * 
 * Esta função inicializa as GPIOs 11 (verde), 12 (azul) e 13 (vermelho), configurando-as como saída
 * e atribuindo nível lógico baixo (LEDs desligados).
 */
void setup_led_rgb() {

    gpio_init(led_vermelho);
    gpio_init(led_verde);
    gpio_init(led_azul);

    gpio_set_dir(led_vermelho, GPIO_OUT);
    gpio_set_dir(led_verde, GPIO_OUT);
    gpio_set_dir(led_azul, GPIO_OUT);

    gpio_put(led_vermelho, 0);
    gpio_put(led_verde, 0);
    gpio_put(led_azul, 0);

}

/**
 * @brief Configura a matriz de LEDs.
 * 
 * Esta função inicializa a máquina de estados que controla a matriz de LEDs, carregando o
 * programa "ws2818b.pio". A matriz começa apagada.
 * 
 * @param pin GPIO da matriz de LEDs.
 */
void setup_leds(uint pin) {

    offset = pio_add_program(pio0, &ws2818b_program);
    
    leds_pio = pio0;
    sm = pio_claim_unused_sm(leds_pio, false);
    
    if (sm < 0) {
        leds_pio = pio1;
        sm = pio_claim_unused_sm(leds_pio, true);
    }

    ws2818b_program_init(leds_pio, sm, offset, pin, 800000.f);

    for (uint i = 0; i < num_leds; ++i) {
        leds[i].R = 0;
        leds[i].G = 0;
        leds[i].B = 0;
    }

}

/**
 * @brief Atribui a cor indicada pelos valores "r" (vermelho), "g" (verde) e "b" (azul) ao LED.
 * 
 * @param index Índice do LED.
 * @param r Duty cycle do LED vermelho na escala 0-255.
 * @param g Duty cycle do LED verde na escala 0-255.
 * @param b Duty cycle do LED azul na escala 0-255.
 */
void set_led(uint index, uint8_t r, uint8_t g, uint8_t b) {

    leds[index].R = r;
    leds[index].G = g;
    leds[index].B = b;

}

/**
 * @brief Atribui valor nulo aos valores "r", "g" e "b" de todos os LEDs da matriz.
 */
void clear_leds() {

    for (uint i = 0; i < num_leds; ++i)
        set_led(i, 0, 0, 0);

}

/**
 * @brief Envia os bytes de configuração ("r", "g" e "b") aos LEDs da matriz, acendendo/apagando os LEDs.
 */
void write_leds() {

    for (uint i = 0; i < num_leds; ++i) {
        pio_sm_put_blocking(leds_pio, sm, leds[i].G);
        pio_sm_put_blocking(leds_pio, sm, leds[i].R);
        pio_sm_put_blocking(leds_pio, sm, leds[i].B);
    }

    sleep_us(100);

}

/**
 * @brief Configura o display OLED.
 * 
 * Esta função inicializa as GPIOs 2 (SDA) e 3 (SCL) para a comunicação serial (I2C) com o display OLED.
 */
void setup_display() {

    i2c_init(i2c1, ssd1306_i2c_clock * 1000);

    gpio_set_function(i2c_sda, GPIO_FUNC_I2C);
    gpio_set_function(i2c_scl, GPIO_FUNC_I2C);

    gpio_pull_up(i2c_sda);
    gpio_pull_up(i2c_scl);

    ssd1306_init();

    calculate_render_area_buffer_length(&frame_area);

}

/**
 * @brief Limpa o display OLED.
 */
void clear_display() {

    memset(ssd, 0, ssd1306_buffer_length);
    render_on_display(ssd, &frame_area);

}

/**
 * @brief Configura o buzzer.
 * 
 * Esta função inicializa a GPIO 21 (buzzer) para operar com PWM.
 */
void setup_buzzer() {

    gpio_init(buzzer);
    gpio_set_dir(buzzer, GPIO_OUT);
    gpio_set_function(buzzer, GPIO_FUNC_PWM);

}

/**
 * @brief Toca uma nota com o buzzer.
 * 
 * @param frequency Frequência da nota.
 * @param duration Duração da nota.
 */
void play_buzzer(uint frequency, uint duration) {

    uint slice_num = pwm_gpio_to_slice_num(buzzer);
    uint channel = pwm_gpio_to_channel(buzzer);

    pwm_set_clkdiv(slice_num, 125);
    pwm_set_wrap(slice_num, 1000000 / frequency);
    pwm_set_chan_level(slice_num, channel, 500000 / frequency);

    pwm_set_enabled(slice_num, true);
    sleep_ms(duration);
    pwm_set_enabled(slice_num, false);

}

/**
 * @brief Configura o módulo RFID.
 * 
 * Esta função inicializa a comunicação serial (SPI) com o módulo RFID. 
 */
void setup_rfid() {

    mfrc = MFRC522_Init();
    PCD_Init(mfrc, spi0);

    sleep_ms(delay);

}

/**
 * @brief Debounce dos botões A, B e C.
 * 
 * Esta função é a rotina de serviço de interrupção do temporizador. Ela é acionada 50 ms após a
 * execução da rotina de serviço de interrupção dos botões. Tal "delay" serve para o sistema ignorar o
 * período transitório. Após os 50 ms, o sistema verifica se, de fato, o botão foi pressionado.
 * Se isso se confirmar, habilita-se a flag do botão correspondente.
 * 
 * @param t Temporizador de 50 ms.
 * 
 * @return Retorna falso para desabilitar o temporizador, ou seja, o disparo é único.
 */
bool debounce(struct repeating_timer *t) {
    
    if (button == 1) {

        if (gpio_get(button_A) == 0){
            
            flag_button_A = true;
        
        }

    } else if (button == 2) {

        if (gpio_get(button_B) == 0){

            flag_button_B = true;

        }

    } else if (button == 3) {

        if (gpio_get(button_C) == 0){

            flag_button_C = true;

        }
    
    }

    button = 0;

    return false;

}

/**
 * @brief Rotina de serviço de interrupção dos botões A, B e C.
 * 
 * Esta função é acionada sempre que uma borda de descida é detectada nas GPIOs associadas aos botões,
 * ou seja, sempre que os botões são pressionados. Apesar de verificar qual botão foi pressionado, ela
 * não altera a flag correspondente. Ela apenas aciona o temporizador de disparo único de 50 ms para
 * realizar o debounce do botão. As flags são alteradas na rotina de serviço do temporizador.
 * 
 * @param gpio GPIO que gerou a interrupção.
 * @param events Evento que produziu a interrupção.
 */
void buttons(uint gpio, uint32_t events) {
    
    if (gpio == button_A) {

        button = 1;

    } else if (gpio == button_B) {

        button = 2;

    } else if (gpio == button_C) {

        button = 3;

    }

    add_repeating_timer_ms(50, debounce, NULL, &timer);

}

/**
 * @brief Configura os botões A, B e C.
 * 
 * Esta função inicializa as GPIOs 5 (botão A), 6 (botão B) e 10 (botão C), configurando-as como
 * entrada, habilitando os resistores de pull-up e configurando as interrupções.
 */
void setup_buttons() {

    gpio_init(button_A);
    gpio_init(button_B);
    gpio_init(button_C);

    gpio_set_dir(button_A, GPIO_IN);
    gpio_set_dir(button_B, GPIO_IN);
    gpio_set_dir(button_C, GPIO_IN);

    gpio_pull_up(button_A);
    gpio_pull_up(button_B);
    gpio_pull_up(button_C);

    gpio_set_irq_enabled_with_callback(button_A, GPIO_IRQ_EDGE_FALL, true, &buttons);
    gpio_set_irq_enabled(button_B, GPIO_IRQ_EDGE_FALL, true);
    gpio_set_irq_enabled(button_C, GPIO_IRQ_EDGE_FALL, true);

}

/**
 * @brief Fornece feedback visual e sonoro ao usuário em caso de liberação do acesso.
 * 
 * Esta função desenha um quadrado em verde na matriz de LEDs, acende o LED RGB em verde, escreve a
 * mensagem "ACESSO LIBERADO" e emite duas notas em sequência caracterizando algo bem sucedido. 
 */
void permitir_acesso() {

    set_led(0, 0, 50, 0);
    set_led(1, 0, 50, 0);
    set_led(2, 0, 50, 0);
    set_led(3, 0, 50, 0);
    set_led(4, 0, 50, 0);
    set_led(5, 0, 50, 0);
    set_led(9, 0, 50, 0);
    set_led(10, 0, 50, 0);
    set_led(14, 0, 50, 0);
    set_led(15, 0, 50, 0);
    set_led(19, 0, 50, 0);
    set_led(20, 0, 50, 0);
    set_led(21, 0, 50, 0);
    set_led(22, 0, 50, 0);
    set_led(23, 0, 50, 0);
    set_led(24, 0, 50, 0);
    write_leds();

    gpio_put(led_vermelho, 0);
    gpio_put(led_verde, 1);
    gpio_put(led_azul, 0);

    k = 0;

    for (uint i = 0; i < count_of(msg_1); i++) {
        ssd1306_draw_string(ssd, 5, k, msg_1[i]);
        k += 8;
    }

    render_on_display(ssd, &frame_area);

    play_buzzer(587, 250);
    play_buzzer(659, 250);

}

/**
 * @brief Fornece feedback visual e sonoro ao usuário em caso de negação do acesso.
 * 
 * Esta função desenha um X em vermelho na matriz de LEDs, acende o LED RGB em vermelho, escreve a
 * mensagem "ACESSO NEGADO" e emite duas notas em sequência caracterizando algo mal sucedido. 
 */
void negar_acesso() {

    set_led(0, 50, 0, 0);
    set_led(4, 50, 0, 0);
    set_led(6, 50, 0, 0);
    set_led(8, 50, 0, 0);
    set_led(12, 50, 0, 0);
    set_led(16, 50, 0, 0);
    set_led(18, 50, 0, 0);
    set_led(20, 50, 0, 0);
    set_led(24, 50, 0, 0);
    write_leds();

    gpio_put(led_vermelho, 1);
    gpio_put(led_verde, 0);
    gpio_put(led_azul, 0);

    k = 0;

    for (uint i = 0; i < count_of(msg_2); i++) {
        ssd1306_draw_string(ssd, 5, k, msg_2[i]);
        k += 8;
    }

    render_on_display(ssd, &frame_area);

    play_buzzer(392, 250);
    play_buzzer(262, 250);

}

/**
 * @brief Fornece feedback visual ao usuário em caso de espera.
 * 
 * Esta função desenha um losango em amarelo na matriz de LEDs. 
 */
void aguardar() {

    set_led(2, 50, 50, 0);
    set_led(6, 50, 50, 0);
    set_led(8, 50, 50, 0);
    set_led(10, 50, 50, 0);
    set_led(14, 50, 50, 0);
    set_led(16, 50, 50, 0);
    set_led(18, 50, 50, 0);
    set_led(22, 50, 50, 0);
    write_leds();

}

/**
 * @brief Fornece feedback visual em caso de configuração.
 * 
 * Esta função desenha um + em qualquer cor, definida pelos valores "r", "g" e "b", na matriz de LEDs.
 * 
 * @param r Duty cycle do LED vermelho na escala 0-255.
 * @param g Duty cycle do LED verde na escala 0-255.
 * @param b Duty cycle do LED azul na escala 0-255.
 */
void configurar(uint8_t r, uint8_t g, uint8_t b) {

    set_led(2, r, g, b);
    set_led(7, r, g, b);
    set_led(10, r, g, b);
    set_led(11, r, g, b);
    set_led(12, r, g, b);
    set_led(13, r, g, b);
    set_led(14, r, g, b);
    set_led(17, r, g, b);
    set_led(22, r, g, b);
    write_leds();    

}

/**
 * @brief Configura o sitema.
 * 
 * Esta função inicializa o sistema, invocando as funções de configuração de todos os periféricos.
 */
void setup() {

    stdio_init_all();

    setup_led_rgb();
    setup_leds(pin_leds);
    setup_display();
    setup_buzzer();
    setup_rfid();
    setup_buttons();

}

/**
 * @brief Configura o sistema e executa o laço principal (máquina de estados).
 * 
 * Esta função invoca, no início e uma única vez, a função de configuração e, depois, entra no laço
 * principal, onde está implementada a máquina de estados do sistema, cujos estados são:
 * 
 * - Estado 0: Espera. Aguarda a aproximação de uma TAG qualquer.
 * - Estado 1: Liberação/Negação. Analisa o UID da TAG lida no estado 0 e libera ou nega o acesso.
 * - Estado 2: Configuração 1. Aguarda a aproximação da TAG mestre para seguir ao estado 3.
 * - Estado 3: Configuração 2. Aguarda a seleção da opção de configuração pelo administrador.
 * - Estado 4: Exclusão. Exclui uma TAG do arranjo das TAGs cadastradas.
 * - Estado 5: Cadastro. Cadastra uma nova TAG.
 * 
 * @return Valor nulo que indica o fim da execução do programa.
 */
int main() {

    // Configura o sistema.
    setup();

    while(1) {

        // Implementa a máquina de estados do sistema.
        switch(estado) {

            // Aguarda a aproximação de uma TAG qualquer.
            case 0:

                // Fornece feedback visual do estado de espera (LED RGB, matriz de LEDs e display OLED).
                gpio_put(led_vermelho, 1);
                gpio_put(led_verde, 1);
                gpio_put(led_azul, 0);

                clear_leds();
                aguardar(); // Amarelo.
                
                clear_display();

                k = 0;

                for (uint i = 0; i < count_of(msg_3); i++) {
                    
                    ssd1306_draw_string(ssd, 5, k, msg_3[i]);
                    k += 8;
                
                }
                
                render_on_display(ssd, &frame_area);    

                // Aguarda a identificação de uma TAG ou o pressionamento do botão C.
                while (!PICC_IsNewCardPresent(mfrc)) {
                    
                    if (flag_button_C == true) {
                        
                        flag_button_A = flag_button_B = flag_button_C = false;
                        estado = 2;
                        break;
                    
                    }
                
                }

                // Se o estado for 0, o sistema identificou uma TAG. Portanto, lê o UID da TAG e avança para o estado 1.
                // Caso contrário, o botão C foi pressionado e o sistema avança para o estado 2.
                if (estado == 0) {
                    
                    PICC_ReadCardSerial(mfrc);
                    PICC_DumpToSerial(mfrc, &(mfrc->uid));
                    estado = 1;
                
                }

                break;

            // Analisa o UID da TAG lida no estado 0 e libera ou nega o acesso.
            case 1: 

                // Desliga o LED RGB, a matriz de LEDs e o display OLED.
                gpio_put(led_vermelho, 0);
                gpio_put(led_verde, 0);
                gpio_put(led_azul, 0);

                clear_leds(); // Apagado.
                
                clear_display();

                // Percorre as linhas do arranjo das TAGs cadastradas à procura da TAG lida.
                for (uint i = 0; i < n_tags; i++) {

                    // Copia os 4 bytes da linha (UID) para a TAG intermediária.
                    for (uint j = 0; j < 4; j++) {

                        tag[j] = tags[i][j];
                    
                    }

                    // Compara o UID da TAG intermediária com o UID da TAG lida.
                    // Se iguais, a TAG lida é uma TAG cadastrada e, portanto, libera o acesso, finaliza a procura e retorna ao estado 0.
                    // Caso contrário, continua a procura.
                    if (memcmp(mfrc->uid.uidByte, tag, 4) == 0) {
                    
                        permitir_acesso(); // Verde.
                        estado = 0;
                        break;
                    
                    }

                }

                // Se o estado for 1, a TAG lida não foi encontrada no arranjo e, portanto, nega o acesso e retorna ao estado 0.
                // Caso contrário, o sistema retorna para o estado 0 com o acesso liberado.
                if (estado == 1) {

                    negar_acesso(); // Vermelho.
                    estado = 0;
                
                }

                // Tempo de feedback visual.
                sleep_ms(delay);

                break;

            // Aguarda a aproximação da TAG mestre para seguir ao estado 3.
            case 2:

                // Fornece feedback visual da parte 1 do estado de configuração (LED RGB, matriz de LEDs e display OLED).
                gpio_put(led_vermelho, 1);
                gpio_put(led_verde, 1);
                gpio_put(led_azul, 1);  

                clear_leds();
                configurar(50, 50, 50); // Branco.
                
                clear_display();

                k = 0;

                for (uint i = 0; i < count_of(msg_4); i++) {

                    ssd1306_draw_string(ssd, 5, k, msg_4[i]);
                    k += 8;
                
                }

                render_on_display(ssd, &frame_area);

                // Aguarda a identificação de uma TAG ou o pressionamento do botão C.
                while (!PICC_IsNewCardPresent(mfrc)) {

                    if (flag_button_C == true){

                        flag_button_A = flag_button_B = flag_button_C = false;
                        estado = 0;
                        break;

                    }
                
                }

                // Se o estado for 2, o sistema identificou uma TAG. Portanto, lê o UID da TAG e verifica se é igual ao UID da TAG mestre.
                // Caso contrário, o botão C foi pressionado e o sistema retorna ao estado 0.
                if (estado == 2) {

                    PICC_ReadCardSerial(mfrc);
                    PICC_DumpToSerial(mfrc, &(mfrc->uid));

                    // Se o UID da TAG corresponder ao UID da TAG mestre, avança para a parte 2 do estado de configuração.
                    if (memcmp(mfrc->uid.uidByte, adm, 4) == 0) {

                        estado = 3;

                    // Caso contrário, nega o acesso às configurações e permanece no estado 2, à espera da TAG mestre.
                    } else {

                        clear_leds();
                        clear_display();

                        negar_acesso();

                        // Tempo de feedback visual.
                        sleep_ms(delay);

                    }

                }

                break;

            // Aguarda a seleção da opção de configuração pelo administrador.
            case 3:

                // Fornece feedback visual da parte 2 do estado de configuração (LED RGB, matriz de LEDs e display OLED).
                gpio_put(led_vermelho, 0);
                gpio_put(led_verde, 0);
                gpio_put(led_azul, 1);

                clear_leds();
                configurar(0, 0, 50); // Azul.

                clear_display();

                k = 0;

                for (uint i = 0; i < count_of(msg_5); i++) {

                    ssd1306_draw_string(ssd, 5, k, msg_5[i]);
                    k += 8;
                
                }

                render_on_display(ssd, &frame_area);

                // Enquanto o estado for 3, ou seja, nenhum botão for pressionado/nenhuma opção for escolhida, o sistema permanece em espera.
                while (estado == 3) {

                    // Se o botão A for pressionado ("EXCLUIR"), o sistema avança para o estado 4.
                    if (flag_button_A == true) {

                        flag_button_A = flag_button_B = flag_button_C = false;
                        estado = 4;                      

                    // Caso contrário, se o botão B for pressionado ("CADASTRAR"), o sistema avança para o estado 5.
                    } else if (flag_button_B == true) {
                        
                        flag_button_A = flag_button_B = flag_button_C = false;
                        estado = 5;
                    
                    // Caso contrário, se o botão C for pressionado ("VOLTAR"), o sistema retorna para o estado 2.
                    } else if (flag_button_C == true) {

                        flag_button_A = flag_button_B = flag_button_C = false;
                        estado = 2;

                    }

                }

                break;

            // Exclui uma TAG da lista de TAGs cadastradas.
            case 4:

                // Fornece feedback visual do estado de exclusão (LED RGB, matriz de LEDs e display OLED).
                gpio_put(led_vermelho, 0);
                gpio_put(led_verde, 0);
                gpio_put(led_azul, 1);

                clear_leds();
                configurar(0, 0, 50); // Azul.

                clear_display();

                k = 0;

                for (uint i = 0; i < count_of(msg_3); i++) {
                    
                    ssd1306_draw_string(ssd, 5, k, msg_3[i]);
                    k += 8;
                
                }
                
                render_on_display(ssd, &frame_area);

                // Aguarda a identificação de uma TAG ou o pressionamento do botão C.
                while (!PICC_IsNewCardPresent(mfrc)) {

                    if (flag_button_C == true){

                        flag_button_A = flag_button_B = flag_button_C = false;
                        estado = 3;
                        break;

                    }
                
                }

                // Se o estado for 4, o sistema identificou uma TAG. Portanto, lê o UID da TAG e avança para o processo de exclusão.
                // Caso contrário, o botão C foi pressionado e o sistema retorna ao estado 3.
                if (estado == 4) {

                    PICC_ReadCardSerial(mfrc);
                    PICC_DumpToSerial(mfrc, &(mfrc->uid));

                    // Se o UID da TAG não corresponder ao UID da TAG mestre, avança para o processo de exclusão.
                    if (memcmp(mfrc->uid.uidByte, adm, 4) != 0) {

                        // Percorre as linhas do arranjo das TAGs cadastradas à procura da TAG lida. 
                        for (uint i = 0; i < n_tags; i++) {

                            // Copia os 4 bytes da linha (UID) para a TAG intermediária.
                            for (uint j = 0; j < 4; j++) {

                                tag[j] = tags[i][j];
                            
                            }

                            // Compara o UID da TAG intermediária com o UID da TAG lida.
                            // Se iguais, a TAG lida é uma TAG cadastrada e, portanto, avança para a exclusão.
                            // Caso contrário, continua a procura.
                            if (memcmp(mfrc->uid.uidByte, tag, 4) == 0) {
                            
                                // Habilita a flag auxiliar para indicar que a TAG estava cadastrada e foi excluída.
                                flag = 1;

                                // Copia os 4 bytes da TAG nula para as posições até então ocupadas pelos bytes do UID da TAG em exclusão.
                                for (uint j = 0; j < 4; j++) {

                                    tags[i][j] = tag_0[j];
                            
                                }

                                // Fornece feedback visual e sonoro da exclusão (LED RGB, matriz de LEDs, display OLED e buzzer).
                                gpio_put(led_vermelho, 1);
                                gpio_put(led_verde, 0);
                                gpio_put(led_azul, 0);

                                clear_leds();
                                configurar(50, 0, 0); // Vermelho.

                                clear_display();

                                k = 0;

                                for (uint i = 0; i < count_of(msg_7); i++) {
                                    
                                    ssd1306_draw_string(ssd, 5, k, msg_7[i]);
                                    k += 8;
                                
                                }
                                
                                render_on_display(ssd, &frame_area);

                                // Feedback sonoro positivo.
                                play_buzzer(587, 250);
                                play_buzzer(659, 250);

                                // Tempo de feedback visual.
                                sleep_ms(delay);

                                break;
                            
                            }

                        }

                        // Se a flag auxiliar for 0, a TAG lida não era uma TAG cadastrada.
                        // Portanto, fornece feedback visual e sonoro indicando que não é possível/necessário excluí-la
                        // e permanece no estado 4 à espera de uma TAG para exclusão.
                        if (flag == 0){

                            gpio_put(led_vermelho, 1);
                            gpio_put(led_verde, 0);
                            gpio_put(led_azul, 1);

                            clear_leds();
                            configurar(50, 0, 50); // Roxo.

                            clear_display();

                            k = 0;

                            for (uint i = 0; i < count_of(msg_9); i++) {
                                        
                                ssd1306_draw_string(ssd, 5, k, msg_9[i]);
                                k += 8;
                                
                            }
                                    
                            render_on_display(ssd, &frame_area);

                            // Feedback sonoro negativo.
                            play_buzzer(392, 250);
                            play_buzzer(262, 250);

                            // Tempo de feedback visual.
                            sleep_ms(delay);                            

                        // Caso contrário, a TAG lida era uma TAG cadastrada e foi excluída.
                        // Portanto, reinicia a flag auxiliar e permanece no estado 4 à espera da próxima TAG para exclusão.
                        } else {

                            flag = 0;

                        }

                    // Caso contrário, a TAG lida corresponde à TAG mestre.
                    // Portanto, fornece feedback visual e sonoro indicando que não é permitido excluí-la
                    // e permanece no estado 4 à espera de uma TAG para exclusão.
                    } else {

                        gpio_put(led_vermelho, 1);
                        gpio_put(led_verde, 0);
                        gpio_put(led_azul, 1);

                        clear_leds();
                        configurar(50, 0, 50); // Roxo.

                        clear_display();

                        k = 0;

                        for (uint i = 0; i < count_of(msg_10); i++) {
                                    
                            ssd1306_draw_string(ssd, 5, k, msg_10[i]);
                            k += 8;
                               
                        }
                                
                        render_on_display(ssd, &frame_area);

                        // Feedback sonoro negativo.
                        play_buzzer(392, 250);
                        play_buzzer(262, 250);

                        // Tempo de feedback visual.
                        sleep_ms(delay); 

                    }

                }  

                break;

            // Cadastra uma nova TAG.
            case 5:

                // Fornece feedback visual do estado de cadastro (LED RGB, matriz de LEDs e display OLED).
                gpio_put(led_vermelho, 0);
                gpio_put(led_verde, 0);
                gpio_put(led_azul, 1);

                clear_leds();
                configurar(0, 0, 50); // Azul.

                clear_display();

                k = 0;

                for (uint i = 0; i < count_of(msg_3); i++) {
                    
                    ssd1306_draw_string(ssd, 5, k, msg_3[i]);
                    k += 8;
                
                }
                
                render_on_display(ssd, &frame_area);

                // Aguarda a identificação de uma TAG ou o pressionamento do botão C.
                while (!PICC_IsNewCardPresent(mfrc)) {

                    if (flag_button_C == true){

                        flag_button_A = flag_button_B = flag_button_C = false;
                        estado = 3;
                        break;

                    }
                
                }

                // Se o estado for 5, o sistema identificou uma TAG. Portanto, lê o UID da TAG e avança para o processo de cadastro.
                // Caso contrário, o botão C foi pressionado e o sistema retorna ao estado 3.
                if (estado == 5) {

                    PICC_ReadCardSerial(mfrc);
                    PICC_DumpToSerial(mfrc, &(mfrc->uid));

                    // Se o UID da TAG não corresponder ao UID da TAG mestre, avança para o processo de cadastro.
                    if (memcmp(mfrc->uid.uidByte, adm, 4) != 0) {

                        // Percorre as linhas do arranjo das TAGs cadastradas à procura da TAG lida.
                        for (uint i = 0; i < n_tags; i++) {

                            // Copia os 4 bytes da linha (UID) para a TAG intermediária.
                            for (uint j = 0; j < 4; j++) {

                                tag[j] = tags[i][j];
                            
                            }

                            // Compara o UID da TAG intermediária com o UID da TAG lida.
                            // Se iguais, a TAG lida é uma TAG cadastrada e, portanto, não é necessário cadastra-la novamente.
                            // O sistema permanece no estado 5 à espera de uma TAG para o cadastro.
                            if (memcmp(mfrc->uid.uidByte, tag, 4) == 0) {

                                // Habilita a flag auxiliar para indicar que a TAG não precisa ser cadastrada.
                                flag = 1;

                                // Fornece feedback visual e sonoro indicando que não é necessário cadastrar a TAG novamente.
                                gpio_put(led_vermelho, 1);
                                gpio_put(led_verde, 0);
                                gpio_put(led_azul, 1);

                                clear_leds();
                                configurar(50, 0, 50); // Roxo.

                                clear_display();

                                k = 0;

                                for (uint i = 0; i < count_of(msg_8); i++) {
                                    
                                    ssd1306_draw_string(ssd, 5, k, msg_8[i]);
                                    k += 8;
                                
                                }
                                
                                render_on_display(ssd, &frame_area);

                                // Feedback sonoro negativo.
                                play_buzzer(392, 250);
                                play_buzzer(262, 250);

                                // Tempo de feedback visual.
                                sleep_ms(delay);

                                break;

                            }

                        }

                        // Se a flag auxiliar for 0, a TAG lida não está cadastrada. Portanto, avança para o processo de cadastro.
                        if (flag == 0){

                            // Percorre as linhas do arranjo das TAGs cadastradas à procura de uma linha vazia.
                            for (uint i = 0; i < n_tags; i++) {

                                // Copia os 4 bytes da linha (UID) para a TAG intermediária.
                                for (uint j = 0; j < 4; j++) {

                                    tag[j] = tags[i][j];
                            
                                }

                                // Compara a TAG intermediária com a TAG nula.
                                // Se iguais, a linha atual (i) está vazia e, portanto, cadastra-se a nova TAG nela.
                                // O sistema permanece no estado 5 à espera de outras TAGs para o cadastro.
                                if (memcmp(tag, tag_0, 4) == 0) {
                                
                                    // Copia os 4 bytes da TAG lida para o arranjo das TAGs cadastradas na linha i.
                                    for (uint j = 0; j < 4; j++) {

                                        tags[i][j] = mfrc->uid.uidByte[j];
                                
                                    }

                                    // Fornece feedback visual e sonoro indicando que a TAG foi cadastrada.
                                    gpio_put(led_vermelho, 0);
                                    gpio_put(led_verde, 1);
                                    gpio_put(led_azul, 0);

                                    clear_leds();
                                    configurar(0, 50, 0); // Verde.

                                    clear_display();

                                    k = 0;

                                    for (uint i = 0; i < count_of(msg_6); i++) {
                                        
                                        ssd1306_draw_string(ssd, 5, k, msg_6[i]);
                                        k += 8;
                                    
                                    }
                                    
                                    render_on_display(ssd, &frame_area);

                                    // Feedback sonoro positivo.
                                    play_buzzer(587, 250);
                                    play_buzzer(659, 250);

                                    // Tempo de feedback visual.
                                    sleep_ms(delay);

                                    break;
                                
                                }
                            
                            }

                        // Caso contrário, a TAG lida não precisou ser cadastrada, pois já estava.
                        // Portanto, reinicia a flag auxiliar e permanece no estado 5 à espera da próxima TAG para cadastro.
                        } else {

                            flag = 0;

                        }

                    // Caso contrário, a TAG lida corresponde à TAG mestre.
                    // Portanto, fornece feedback visual e sonoro indicando que não é necessário cadastra-la
                    // e permanece no estado 5 à espera de uma TAG para cadastro.
                    } else {

                        gpio_put(led_vermelho, 1);
                        gpio_put(led_verde, 0);
                        gpio_put(led_azul, 1);

                        clear_leds();
                        configurar(50, 0, 50); // Roxo.

                        clear_display();

                        k = 0;

                        for (uint i = 0; i < count_of(msg_10); i++) {
                                    
                            ssd1306_draw_string(ssd, 5, k, msg_10[i]);
                            k += 8;
                               
                        }
                                
                        render_on_display(ssd, &frame_area);

                        // Feedback sonoro negativo.
                        play_buzzer(392, 250);
                        play_buzzer(262, 250);

                        // Tempo de feedback visual.
                        sleep_ms(delay);

                    }

                }

                break;

            default:

                break;

        }

    }

    return 0;

}