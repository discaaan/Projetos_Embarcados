# Sistema de Controle de Acesso Físico

O controle de acesso a ambientes físicos restritos, como propriedades, setores, salas ou móveis, é uma preocupação constante em todos os lugares. Os métodos de autenticação mais comuns são aqueles baseados em recursos humanos (recepcionistas e guardas) e mecânicos (chaves físicas). Com o avanço da tecnologia, soluções baseadas em recursos eletrônicos (cartões de proximidade e biometria) ganharam popularidade pela confiabilidade.[^1] O objetivo deste projeto é desenvolver um sistema de controle de acesso físico com autenticação via cartão de proximidade (RFID). Mediante a apresentação do cartão, o sistema liberará o acesso com indicação visual e sonora.

## Funcionalidades

- Controla o acesso por meio de TAGs RFID.

- Apresenta instruções aos usuários através do _display_ OLED.

- Fornece _feedback_ visual e sonoro aos usuários através da matriz de LEDs, do LED RGB e do _buzzer_.

- Permite o cadastro de TAGs mediante a apresentação da TAG mestre.

- Permite a exclusão de cadastros mediante a apresentação da TAG mestre.

## Componentes de _Hardware_

- **Microcontrolador:** RP-2040.

- **Placa de prototipagem:** BitDogLab (Raspberry Pi Pico).

- **Sensores:** não se aplica.

- **Atuadores:** LEDs e _buzzer_.

- **Interfaces:** _display_ OLED e matriz de LEDs.

- **Fontes de alimentação:** micro USB.

- **Outros:** botões e módulo RFID MFRC522.

## Arquitetura do Sistema

### Diagrama de Blocos:

<img src="imagens/diagrama-de-blocos.jpg" width="75%">

## Fluxo de Controle Principal

<img src="imagens/fluxograma.png" width="75%">

## Implementação Física de _Hardware Off-board_

### Esquemático do Circuito _Off-board_:

<img src="imagens/esquematico.png" width="75%">

### _Layout_ da PCB:

Não se aplica.

## Interface com Mundo Físico

### Sinais de Entrada:

- **Módulo RFID MFRC522:** lê o UID das TAGs por radiofrequência.

- **Botão A:** na etapa de configuração, atua como "excluir".

- **Botão B:** na etapa de configuração, atua como "cadastrar".

- **Botão C:** na etapa de espera, atua como "configurar"; na etapa de configuração, atua como "voltar".

### Sinais de Saída:

- **_Display_ OLED:** apresenta instruções aos usuários.

- **Matriz de LEDs:** fornece _feedback_ visual aos usuários.

- **LED RGB:** fornece _feedback_ visual aos usuários, representando um atuador mecânico (chave eletromagnética).

- **_Buzzer_:** fornece _feedback_ sonoro aos usuários.

## Instalação e Configuração

### Pré-requisitos:

- BitDogLab.[^2]

- Cabo micro USB para USB.

- Módulo RFID MFRC522 (com TAGs) e cabos para conexão.

- Computador (Windows, macOS ou Linux).

- Visual Studio Code.[^3]

- Bibliotecas: ssd1306, mfrc522, ws2818b (vide pastas [include](controle_de_acesso/include) e [src](controle_de_acesso/src)).

### Conexão dos Dispositivos _Off-board_:

As conexões da BitDogLab com o módulo RFID MFRC522 estão apresentadas no **Esquemático do Circuito _Off-board_**. Não são necessários circuitos adicionais.

### Carregamento do _Firmware_:

Siga os seguintes passos para carregar o _firmware_ que implementa o sistema de controle de acesso físico na BitDogLab:

- Abra o Visual Studio Code;

- Conecte a BitDogLab ao computador;

- Conecte o DAP-Link à BitDogLab e, depois, ao computador;

- Instale a extensão da Raspberry Pi Pico em _Extensions_ --> _Search Extension_ --> "Raspberry Pi Pico";

- Importe a pasta [controle_de_acesso](controle_de_acesso) no VS Code através da extensão da Raspberry Pi Pico;

- Abra o _firmware_ ([controle_de_acesso.c](controle_de_acesso/src/controle_de_acesso.c)) no VS Code;

- Execute o programa no modo de depuração em _Run_ --> _Start Debugging_ (ou F5).

## Testes de Validação

A seguir, apresenta-se uma série de registros fotográficos do teste de validação. Ao leitor, recomenda-se utilizá-los como tutorial de uso do _firmware_.

**1.** O sistema aguarda a leitura da TAG.

<img src="imagens/01.jpg" width="75%">

### 

**2.** Se a TAG lida não for uma TAG cadastrada, o sistema nega o acesso.

<img src="imagens/02.jpg" width="75%">

### 

**3.** Se a TAG lida for uma TAG cadastrada, o sistema libera o acesso.

<img src="imagens/03.jpg" width="75%">

### 

**4.** Se o botão C for pressionado, o sistema avança para a primeira parte do estado de configuração, à espera da TAG mestre.

<img src="imagens/04.jpg" width="75%">

### 

**5.** Se a TAG lida não for a TAG mestre, o sistema nega o acesso.

<img src="imagens/05.jpg" width="75%">

### 

**6.** Se a TAG lida for a TAG mestre, o sistema avança para a segunda parte do estado de configuração.

<img src="imagens/06.jpg" width="75%">

### 

**7.** Se o botão B for pressionado, o sistema avança para o cadastro. Neste estado, o sistema cadastra a TAG se ela não constar na lista de TAGs cadastradas.

<img src="imagens/07.jpg" width="75%">

### 

**8.** Se a TAG lida for uma TAG cadastrada, ignora o cadastro.

<img src="imagens/08.jpg" width="75%">

### 

**9.** Se a TAG lida for a TAG mestre, ignora o cadastro.

<img src="imagens/09.jpg" width="75%">

### 

**10.** Se o botão A for pressionado, o sistema avança para a exclusão. Neste estado, o sistema exclui a TAG se ela constar na lista de TAGs cadastradas.

<img src="imagens/10.jpg" width="75%">

### 

**11.** Se a TAG lida não for uma TAG cadastrada, ignora a exclusão.

<img src="imagens/11.jpg" width="75%">

### 

**12.** Se a TAG lida for a TAG mestre, ignora a exclusão.

<img src="imagens/12.jpg" width="75%">

## Limitações

- O sistema suporta o cadastro de, no máximo, 100 TAGs.

- A exclusão de cadastros é feita apenas mediante a apresentação da TAG correspondente.

- Não é possível alterar a TAG mestre, senão via alteração do _firmware_.

## Autores

Diego Scandiuzzi Murrer (R.A. 206371)

Vanderlei Toledo Júnior (R.A. 206631)

Vinícius dos Santos Ribeiro (R.A. 206643)

[^1]: Wikipédia. **Controle de Acesso.** 2025. Disponível em: <https://pt.wikipedia.org/wiki/Controle_de_acesso>.
[^2]: **BitDogLab.** Disponível em: https://bitdoglab.webcontent.website/.
[^3]: **Visual Studio Code.** Disponível em: https://code.visualstudio.com/.