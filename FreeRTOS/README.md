# FreeRTOS para Controle do LED RGB

O FreeRTOS[^1] é um sistema operacional em tempo real para microcontroladores e microprocessadores de pequeno porte, como o RP-2040 da Raspberry Pi Pico. Neste projeto, ele foi utilizado para gerenciar as tarefas de um sistema de controle da cor do LED RGB, como alternativa ao algoritmo _bare-metal_.

## Funcionalidades

- Controla a cor do LED RGB por meio do botão C.

- Apresenta o estado do botão C e a cor do LED RGB no _display_ OLED.

## Componentes de _Hardware_

- **Microcontrolador:** RP-2040.

- **Placa de Prototipagem:** BitDogLab (Raspberry Pi Pico).

- **Sensores:** não se aplica.

- **Atuadores:** LED RGB.

- **Interfaces:** _display_ OLED.

- **Fontes de Alimentação:** micro USB.

- **Outros:** botão C.

## Arquitetura do Sistema

### Diagrama de Blocos:

<img src="imagens/diagrama-de-blocos.jpg" width="75%">

## Fluxo de Controle Principal

O controle das tarefas é realizado pelo FreeRTOS. São 4 tarefas:

- **Tarefa 1:** Monitoramento do botão.

    - Os bits 0, 1 e 2 do **Event Group** são utilizados para sinalizar a mudança de estado do botão. Os bits 0 e 1 indicam que o botão foi pressionado. O bit 2 indica que o botão foi solto.

- **Tarefa 2:** Controle da cor do LED RGB.

    - O bit 0 do **Event Group** é monitorado. A ativação dele determina a alteração do estado do LED RGB. Em seguida, a cor do LED RGB é enviada para a **Queue**.

- **Tarefa 3:** Exibição da mensagem do estado do botão no _display_ OLED.

    - Os bits 1 e 2 do **Event Group** são monitorados. A ativação deles determina a mensagem no display OLED. A ativação do bit 1 indica que o botão está pressionado ("BOTAO ON"). A ativação do bit 2 indica que o botão está solto ("BOTAO OFF"). O **Mutex** é utilizado para garantir o acesso exclusivo ao display OLED.

- **Tarefa 4:** Exibição da mensagem da cor do LED RGB no _display_ OLED.

    - A cor do LED RGB é recebida da **Queue** e exibida na segunda linha do display OLED. O **Mutex** é utilizado para garantir o acesso exclusivo ao display OLED.

## Implementação Física de _Hardware Off-board_

### Esquemático do Circuito _Off-board_:

Não se aplica.

### _Layout_ da PCB:

Não se aplica.

## Interface com Mundo Físico

### Sinais de Entrada:

- **Botão C:** controla a cor do LED RGB.

### Sinais de Saída:

- **_Display_ OLED:** apresenta o estado do botão C e a cor do LED RGB.

- **LED RGB:** acende nas cores vermelho, verde e azul.

## Instalação e Configuração

### Pré-requisitos:

- BitDogLab.[^2]

- Cabo micro USB para USB.

- Computador (Windows, macOS ou Linux).

- Visual Studio Code.[^3]

- Bibliotecas: ssd1306 (vide pasta [src](freertos_led/src)).

### Conexão dos Dispositivos _Off-board_:

Não se aplica.

### Carregamento do _Firmware_:

Siga os seguintes passos para carregar o _firmware_ que implementa o FreeRTOS para controle da cor do LED RGB na BitDogLab:

- Abra o Visual Studio Code;

- Conecte a BitDogLab ao computador;

- Conecte o DAP-Link à BitDogLab e, depois, ao computador;

- Instale a extensão da Raspberry Pi Pico em _Extensions_ --> _Search Extension_ --> "Raspberry Pi Pico";

- Importe a pasta [freertos_led](freertos_led) no VS Code através da extensão da Raspberry Pi Pico;

- Ajuste o caminho na linha 50 do arquivo [tasks](freertos_led/.vscode/tasks.json);

- Abra o _firmware_ ([main.c](freertos_led/src/main.c)) no VS Code;

- Execute o programa no modo de depuração em _Run_ --> _Start Debugging_ (ou F5).

## Testes de Validação

A seguir, apresenta-se uma série de registros fotográficos do teste de validação. Ao leitor, recomenda-se utilizá-los como tutorial de uso do _firmware_.

**1.** Estado 0 (Vermelho).

<img src="imagens/01.jpg" width="75%">

### 

**2.** Transição do Estado 0 para o Estado 1.

<img src="imagens/02.jpg" width="75%">

### 

**3.** Estado 1 (Verde).

<img src="imagens/03.jpg" width="75%">

### 

**4.** Transição do Estado 1 para o Estado 2.

<img src="imagens/04.jpg" width="75%">

### 

**5.** Estado 2 (Azul).

<img src="imagens/05.jpg" width="75%">

### 

**6.** Transição do Estado 2 para o Estado 0.

<img src="imagens/06.jpg" width="75%">

## Limitações

Não se aplica.

## Autores

Diego Scandiuzzi Murrer (R.A. 206371)

Vanderlei Toledo Júnior (R.A. 206631)

Vinícius dos Santos Ribeiro (R.A. 206643)

[^1]: **FreeRTOS**. Disponível em: <https://www.freertos.org/>.
[^2]: **BitDogLab.** Disponível em: https://bitdoglab.webcontent.website/.
[^3]: **Visual Studio Code.** Disponível em: https://code.visualstudio.com/.