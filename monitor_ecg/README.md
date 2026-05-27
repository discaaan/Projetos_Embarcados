# Monitor de ECG via Bluetooth

As doenças cardiovasculares são a principal causa de morte no mundo.[^1] Muitas delas são diagnosticadas a partir de exames cardiológicos simples que avaliam a saúde do coração, como o eletrocardiograma (ECG), o ecocardiograma, o teste ergométrico, o Holter e a MAPA. O ECG, em particular, é a reprodução gráfica da atividade elétrica do coração. Os sinais elétricos são registrados por eletrodos conectados à superfície do corpo, geralmente na região do tronco.[^2] O objetivo deste projeto é desenvolver um monitor de ECG. A BitDogLab será responsável por coletar os dados com o módulo AD8232 e enviá-los ao celular via Bluetooth.

## Funcionalidades

- Adquire o eletrocardiograma (ECG).

- Transmite os dados do ECG via Bluetooth.

- Apresenta os dados do ECG no celular ou computador.

## Componentes de _Hardware_

- **Microcontrolador:** RP-2040.

- **Placa de Prototipagem:** BitDogLab (Raspberry Pi Pico).

- **Sensores:** não se aplica.

- **Atuadores:** LED RGB.

- **Interfaces:** _display_ OLED.

- **Fontes de Alimentação:** micro USB.

- **Outros:** botões, módulo HC-06 (Bluetooth) e módulo AD8232 (ECG).

## Arquitetura do Sistema

### Diagrama de Blocos:

<img src="imagens/diagrama-de-blocos.jpg" width="75%">

## Fluxo de Controle Principal

<img src="imagens/fluxograma.jpg" width="75%">

## Implementação Física de _Hardware Off-board_

### Esquemático do Circuito _Off-board_:

<img src="imagens/esquematico.png" width="75%">

### _Layout_ da PCB:

<img src="imagens/pcb.png" width="75%">

## Interface com Mundo Físico

### Sinais de Entrada:

- **Botão A:** no estado de espera, atua como "transmitir para o celular"; nos estados de transmissão, não possui função.

- **Botão B:** no estado de espera, atua como "transmitir para o computador"; nos estados de transmissão, não possui função.

- **Botão C:** na estado de espera, não possui função; nos estados de transmissão, atua como "voltar".

- **Módulo HC-06:** recebe dados via Bluetooth.

- **Módulo AD8232:** adquire o eletrocardiograma (ECG).

### Sinais de Saída:

- **_Display_ OLED:** apresenta instruções aos usuários.

- **LED RGB:** fornece _feedback_ visual aos usuários.

- **Módulo HC-06:** transmite dados via Bluetooth.

## Instalação e Configuração

### Pré-requisitos:

- BitDogLab.[^3]

- Cabo micro USB para USB.

- Módulo HC-06, módulo AD8232 e cabos para conexão.

- Computador (Windows, macOS ou Linux).

- Visual Studio Code.[^4]

- Bibliotecas: ssd1306 (vide pastas [include](monitor_de_ecg/include) e [src](monitor_de_ecg/src)).

### Conexão dos Dispositivos _Off-board_:

As conexões da BitDogLab com os módulos estão apresentadas no **Esquemático do Circuito _Off-board_**. Não são necessários circuitos adicionais. O módulo AD8232 já possui um resistor de _pull-up_ para o pino SDN. Neste projeto, outro resistor de _pull-up_ foi adicionado apenas porque o resistor do módulo utilizado estava queimado.

### Conexão dos Eletrodos do Módulo AD8232:

As conexões dos eletrodos do módulo AD8232 com o corpo estão apresentadas na imagem a seguir.[^5] Cada eletrodo é identificado por uma cor (vermelho, amarelo ou verde).

<img src="imagens/eletrodos.jpg" width="75%">

### Carregamento do _Firmware_:

Siga os seguintes passos para carregar o _firmware_ na BitDogLab:

- Abra o Visual Studio Code;

- Conecte a BitDogLab ao computador;

- Conecte o DAP-Link à BitDogLab e, depois, ao computador;

- Instale a extensão da Raspberry Pi Pico em _Extensions_ --> _Search Extension_ --> "Raspberry Pi Pico";

- Importe a pasta [monitor_de_ecg](monitor_de_ecg) no VS Code através da extensão da Raspberry Pi Pico;

- Abra o _firmware_ ([monitor_de_ecg.c](monitor_de_ecg/src/monitor_de_ecg.c)) no VS Code;

- Execute o programa no modo de depuração em _Run_ --> _Start Debugging_ (ou F5).

## Testes de Validação

A seguir, apresenta-se o teste de validação. Ao leitor, recomenda-se utilizá-lo como tutorial de uso do _firmware_.

**1.** O sistema pisca a mensagem de introdução "Monitor de ECG" durante a inicialização.

<img src="imagens/01.jpg" width="75%">

### 

**2.** No estado de espera, o sistema aguarda o pressionamento dos botões A ou B.

<img src="imagens/02.jpg" width="75%">

### 

**3.1.** Se o botão A for pressionado, o sistema avança para o estado de transmissão para o celular.

<img src="imagens/03.jpg" width="75%">

### 

**3.2.** No celular, deve-se executar o aplicativo Bluetooth Terminal/Graphics[^6] (com o sistema no estado de tranmissão para o celular).

<img src="imagens/04.jpg" width="75%">

### 

**4.1.** Se o botão B for pressionado, o sistema avança para o estado de transmissão para o computador.

<img src="imagens/05.jpg" width="75%">

### 

**4.2.** No computador, deve-se executar o código [monitor.py](monitor_de_ecg/python/monitor.py) (com o sistema no estado de tranmissão para o computador).

<img src="imagens/06.png" width="75%">

### 

**5.** Nos estados de transmissão, se o botão C for pressionado, o sistema retona ao estado de espera.

<img src="imagens/07.jpg" width="75%">

## Limitações

- Não calcula os parâmetros do ECG.

- Não permite controle via Bluetooth.

- Não fornece diagnóstico.

## Autores

Diego Scandiuzzi Murrer (R.A. 206371)

Vanderlei Toledo Júnior (R.A. 206631)

Vinícius dos Santos Ribeiro (R.A. 206643)

[^1]: Wikipédia. **Eletrocardiograma.** 2025. Disponível em: https://pt.wikipedia.org/wiki/Eletrocardiograma.
[^2]: WHO. **The Top 10 Causes of Death.** 2024. Disponível em: https://www.who.int/news-room/fact-sheets/detail/the-top-10-causes-of-death.
[^3]: **BitDogLab.** Disponível em: https://bitdoglab.webcontent.website/.
[^4]: **Visual Studio Code.** Disponível em: https://code.visualstudio.com/.
[^5]: Alam, M. **ECG Graph Monitoring with AD8232.** 2022. Disponível em: https://how2electronics.com/ecg-monitoring-with-ad8232-ecg-sensor-arduino/.
[^6]: **Bluetooth Terminal/Graphics**. Disponível em: https://bluetooth-graphics.br.aptoide.com/app.