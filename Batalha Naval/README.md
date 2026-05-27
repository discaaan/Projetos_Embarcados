# Batalha Naval

A batalha naval é um clássico jogo de tabuleiro de dois jogadores, cujo objetivo é descobrir e, então, "bombardear" as embarcações do oponente. No início da partida, os jogadores escolhem, sem revelar ao adversário, as posições das suas embarcações em uma matriz quadrada. Depois, em turnos alternados, eles tentam atingir os barcos do oponente, escolhendo uma posição para "atacar". Vence aquele que derrubar primeiro todos os barcos do adversário.[^1] Este projeto implementa a batalha naval na BitDogLab, com o intuito de tornar o jogo mais interativo e portátil que as versões tradicionais (com tabuleiros volumosos e muitas peças).

## Funcionalidades

- Apresenta as instruções aos jogadores através do _display_ OLED.

- Identifica os jogadores por cores (amarelo e roxo) com o LED RGB.

- Recebe os comandos por meio dos botões e do _joystick_.

- Implementa o "campo de batalha" na matriz de LEDs.

- Permite, por jogador, o posicionamento de 3 barcos de 2 posições (LEDs) na vertical ou horizontal.

- Permite recomeçar o posicionamento dos barcos em caso de erro.

- Fornece a opção de escolha automática das posições dos barcos.

- Fornece _feedback_ visual (matriz de LEDs) e sonoro (_buzzer_) para os erros e acertos durante a "batalha".

- Permite o início de nova partida após o encerramento da atual.

## Componentes de _Hardware_

- **Microcontrolador:** RP-2040.

- **Placa de prototipagem:** BitDogLab (Raspberry Pi Pico).

- **Sensores:** nenhum.

- **Atuadores:** LEDs e _buzzer_.

- **Interfaces:** _display_ OLED e matriz de LEDs.

- **Fontes de alimentação:** micro USB.

- **Outros:** botões, _joystick_ e ADC.

## Arquitetura do Sistema

### Diagrama de Blocos:

<img src="images/diagrama-de-blocos.jpg" width="75%">

## Fluxo de Controle Principal

<img src="images/fluxograma.jpg" width="75%">

## Implementação Física de _Hardware Off-board_

### Esquemático do Circuito _Off-board_:

Não se aplica.

### _Layout_ da PCB:

Não se aplica.

## Interface com Mundo Físico

### Sinais de Entrada:

- **Botão A:** na etapa de posicionamento, atua como "voltar/limpar"; na etapa de ataque, atua como "selecionar/confirmar".

- **Botão B:** na etapa de posicionamento, atua como "posicionar automaticamente"; na etapa de ataque, atua como "selecionar/confirmar".

- **Botão C:** na etapa de posicionamento, atua como "selecionar"; na etapa de ataque, atua como "selecionar/confirmar".

- **_Joystick_:** em ambas as etapas, é responsável por movimentar o cursor na matriz de LEDs.

### Sinais de Saída:

- **_Display_ OLED:** apresenta algumas instruções para os jogadores.

- **Matriz de LEDs:** implementa o campo de batalha, seja na etapa de posicionamento dos barcos ou na etapa de ataque.

- **LED RGB:** indica o jogador por meio da cor (amarelo para o jogador A e roxo para o jogador B).

- **_Buzzer_:** emite um _feedback_ sonoro durante a batalha.

## Instalação e Configuração

### Pré-requisitos:

- BitDogLab.[^2]

- Cabo micro USB para USB.

- Computador (Windows, macOS ou Linux).

- Thonny IDE.[^3]

- Bibliotecas: ssd1306.[^4]

### Conexão dos Dispositivos _Off-board_:

Não se aplica.

### Carregamento do Firmware:

Siga os seguintes passos para carregar o _firmware_ que implementa o jogo de batalha naval na BitDogLab:

- Abra o Thonny IDE;

- Conecte a BitDogLab ao computador;

- Selecione o interpretador "MicroPython (Raspberry Pi Pico)". O _shell_ do Thonny IDE confirmará a conexão;

- Abra o _firmware_ (_batalha_naval.py_) no Thonny IDE;

- Clique em _File_ --> _Save as_... (Arquivo --> Salvar como...) e escolha a opção "Raspberry Pi Pico";

- Salve o arquivo como _main.py_;

- Reinicie a placa via botão _reset_ ou desconectando e reconectando a energia.

## Testes de Validação

A seguir, apresenta-se uma série de imagens dos testes de validação. Ao leitor, recomenda-se utilizá-las como tutorial de uso do _firmware_.

**1.** O jogo começa com a rotina de introdução. O display mostra o nome do jogo e o logotipo na matriz de LEDs pisca 3 vezes em branco.

### 

<img src="images/parte-0.jpg" width="50%">

### 

**2.** Em seguida, com o logotipo aceso (em branco), o sistema aguarda o pressionamento de qualquer botão (A, B ou C) para iniciar o jogo. 

### 

<img src="images/parte-1.jpg" width="50%">

### 

**3.** O jogador A (amarelo) é o primeiro a escolher a posição dos barcos. O _joystick_ deve ser utilizado para movimentar o cursor.

### 

<img src="images/parte-2.jpg" width="50%">

### 

**4.** Uma vez escolhida a posição, o botão C (superior) deve ser utilizado para selecionar a posição.

### 

<img src="images/parte-3.jpg" width="50%">

### 

**5.** As posições permitidas para a segunda posição do barco são limitadas. Elas serão indicadas pelo LEDs piscando em verde ao redor da primeira posição. A escolha deve ser realizada com o _joystick_, movimentando-o na direção desejada. Os botões não são funcionais nesta parte.

### 

<img src="images/parte-4.jpg" width="50%">

### 

**6.** Após o posicionamento do primeiro barco, repete-se os itens 4 e 5 até que os 3 barcos estejam posicionados. Obviamente, os barcos não podem se sobrepor. Por isso, se o cursor for posicionado sobre uma posição ocupada, o LED ficará vermelho.

### 

<img src="images/parte-6.jpg" width="50%">

### 

**7.** Pode-se pressionar o botão A (esquerdo) para limpar a matriz e recomeçar o posicionamento dos barcos.

### 

<img src="images/parte-7.jpg" width="50%">

### 

**8.** Pode-se pressionar o botão B (direito) para ativar o modo de posicionamento automático. Neste modo, o sistema posiciona os barcos aleatoriamente. Finalizado o posicionamento do jogador A, deve-se pressionar o botão B para continuar.

### 

<img src="images/parte-8.jpg" width="50%">

### 

**9.** O jogador B (roxo) é o segundo a escolher a posição dos barcos. Repete-se os itens 3, 4, 5, 6, 7 e 8.

### 

<img src="images/parte-9.jpg" width="50%">

### 

**10.** Finalizado o posicionamento de ambos os jogadores, a batalha começa. Nesta etapa, cada jogador poderá atacar uma posição por vez. A posição para o ataque é escolhida com o _joystick_ e selecionada com qualquer botão. Se o ataque for bem-sucedido, o _feedback_ sonoro é positivo e o LED acende na cor do adversário, indicando que um barco inimigo foi atingido. Se o ataque for mal-sucedido, o _feedback_ sonoro é negativo e o LED acende na cor azul, indicando que a água foi atingida.

### 

<img src="images/parte-11.jpg" width="50%">

### 

**11.** O item 10 é repetido até um dos jogadores executar o ataque à última posição não atingida dos barcos do oponente.

### 

<img src="images/parte-12.jpg" width="50%">

### 

**12.** O vencedor é anunciado pelo _display_ OLED, pela matriz de LEDs e pelo LED RGB.

### 

<img src="images/parte-13.jpg" width="50%">

## Limitações

- Não permite a escolha do número de barcos. O número é fixo (3 barcos).

- Não permite a escolha do tamanho dos barcos. O tamanho é fixo (2 posições/LEDs).

- Não permite aos jogadores reverem as posições dos seus barcos após o posicionamento.

## Autores

Diego Scandiuzzi Murrer (R.A. 206371)

Vanderlei Toledo Júnior (R.A. 206631)

Vinícius dos Santos Ribeiro (R.A. 206643)

[^1]: Wikipédia. **Batalha naval (jogo).** 2024. Disponível em: <https://pt.wikipedia.org/wiki/Batalha_naval_(jogo)>.
[^2]: **BitDogLab.** Disponível em: https://bitdoglab.webcontent.website/.
[^3]: **Thonny IDE.** Disponível em: https://thonny.org/.
[^4]: **ssd1306.** Disponível em: https://pypi.org/project/micropython-ssd1306/.