#!/usr/bin/env python3

# ----------------------------------------------------------------------------------------------------------------------------------------------

## 
# @file batalha-naval.py
#
# @brief Implementação do jogo de batalha naval na BitDogLab.
#
# A batalha naval é um clássico jogo de tabuleiro de dois jogadores, cujo objetivo é descobrir e, então, "bombardear" as embarcações
# do oponente. No início da partida, os jogadores escolhem, sem revelar ao adversário, as posições das suas embarcações em uma matriz
# quadrada. Depois, em turnos alternados, eles tentam atingir os barcos do oponente, escolhendo uma posição para "atacar". Vence aquele
# que derrubar primeiro todos os barcos do adversário. Este projeto implementa a batalha naval na BitDogLab, com o intuito de tornar
# o jogo mais interativo e portátil que as versões tradicionais (com tabuleiros volumosos e muitas peças).
#
# @authors
# - Diego Scandiuzzi Murrer (R.A. 206371)
# - Vanderlei Toledo Júnior (R.A. 206631)
# - Vinícius dos Santos Ribeiro (R.A. 206643)
#
# @date 27/08/2025

# ----------------------------------------------------------------------------------------------------------------------------------------------

# Bibliotecas

# ----------------------------------------------------------------------------------------------------------------------------------------------

# Importa as bibliotecas para o uso dos recursos do microcontrolador.
from machine import Pin, SoftI2C, ADC, PWM, Timer
# Importa a biblioteca para a comunicação com a matriz de LEDs.
from neopixel import NeoPixel
# Importa a biblioteca para a comunicação com o display OLED.
from ssd1306 import SSD1306_I2C
# Importa a biblioteca para o uso de espera ativa.
from time import sleep
# Importa a biblioteca para o posicionamento aleatório dos barcos.
import random

# ----------------------------------------------------------------------------------------------------------------------------------------------

# Funções

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Acende o LED RGB na cor indicada pelos valores de r (vermelho), g (verde) e b (azul) na escala 0-255.
#
# @param r Duty cycle do LED vermelho na escala 0-255.
# @param g Duty cycle do LED verde na escala 0-255.
# @param b Duty cycle do LED azul na escala 0-255.

def led(r, g, b):
    
    led_vermelho.duty_u16(int(r * 65535 / 255))
    led_verde.duty_u16(int(g * 65535 / 255))
    led_azul.duty_u16(int(b * 65535 / 255))

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Apaga a matriz de LEDs.

def apagar_matriz():
    
    matriz.fill((0, 0, 0))
    matriz.write()

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Apaga o display OLED.

def apagar_display():
    
    display.fill(0)
    display.show()

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Acende um barco na matriz de LEDs na cor indicada pelos valores de r (vermelho), g (verde) e b (azul) na escala 0-255.
#
# @param r Duty cycle do LED vermelho na escala 0-255.
# @param g Duty cycle do LED verde na escala 0-255.
# @param b Duty cycle do LED azul na escala 0-255.

def logotipo(r, g, b):
    
    matriz[1] = (r, g, b)
    matriz[2] = (r, g, b)
    matriz[3] = (r, g, b)
    matriz[5] = (r, g, b)
    matriz[6] = (r, g, b)
    matriz[7] = (r, g, b)
    matriz[8] = (r, g, b)
    matriz[9] = (r, g, b)
    matriz[12] = (r, g, b)
    matriz[17] = (r, g, b)
    matriz[18] = (r, g, b)
    matriz[22] = (r, g, b)
    matriz.write()

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Faz uma introdução visual do jogo, isto é, escreve o nome no display e faz o logotipo (barco) piscar na matriz de LEDs, em branco.

def introducao():
    
    led(0, 0, 0) # Apagado.
    apagar_matriz()
    apagar_display()
    
    display.text("BATALHA", 36, 24, 1)
    display.text("NAVAL", 44, 36, 1)
    display.show()
    
    for i in range(3):
        
        logotipo(50, 50, 50) # Branco.
        sleep(0.5)
        apagar_matriz()
        sleep(0.5)

    logotipo(50, 50, 50) # Branco.

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Implementa a etapa de posicionamento dos barcos.
#
# A função é executada até o jogador posicionar os 3 barcos de 2 posições (LEDs). As posições são salvas em uma matriz que representa a
# matriz de LEDs. Os elementos da matriz são, no início do programa, nulos. Quando uma posição é escolhida, atribui-se o valor 1 ao
# respectivo elemento. Assim, posição a posição, o jogador cria, no programa, uma matriz de referência, cujos elementos de valor 1
# indicam as posições ocupadas pelos seus barcos.
#
# A movimentação do cursor na matriz de LEDs é realizada através do joystick. O cursor começa na posição central (2, 2) e, de acordo
# com o movimento do joystick, ele avança ou recua uma linha ou coluna. A comunicação entre o joystick e o microcontrolador é realizado
# pelo conversor analógico-digital. A linha é modificada (-1 ou +1) quando o valor do eixo Y do joystick supera valores pré-definidos,
# enquanto a coluna é modificada (-1 ou +1) quando o valor do eixo X supera tais valores.
#
# A escolha de uma posição é confirmada com o botão C. Uma vez escolhido o primeiro ponto do barco, a depender das posições dos outros
# barcos, são habilitadas até quatro opções para o segundo ponto: imediatamente à esquerda, imediatamente à direita, imediatamente acima
# ou imediatamente abaixo. Os barcos não podem ser posicionados na diagonal, bem como não podem ser dividos pelas fronteiras da matriz.
# As opções disponíveis para o segundo ponto são visualmente indicadas pelos LEDs, piscando em verde.
#
# Se o jogador cometer um erro durante o posicionamento dos barcos ou mudar de ideia, ele pode recomeçar a etapa de posicionamento com
# o botão A. O botão A reinicia o valor das variáveis (matriz de posições, número de barcos, ponto atual, linha e coluna do cursor).
#
# Se o jogador não quiser escolher a posição dos barcos, um a um, ele pode usar o botão B para executar o posicionamento automático.
# Nesta opção, o sistema escolhe as posições dos barcos de maneira aleatória.
#
# @return A matriz com as posições do barcos.

def posicoes_dos_barcos():
    
    global estado_A
    global estado_B
    global estado_C

    # Matriz de posições dos barcos. As posições ocupadas são indicadas pelo valor 1.
    posicoes = [[0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0]]
    # Número de barcos posicionados.
    barcos = 0
    # Ponto (1 ou 2) do barco (1, 2 ou 3) que está sendo posicionado.
    ponto = 1
    # Linha da posição do cursor.
    lin = 2
    # Coluna da posição do cursor.
    col = 2
    
    # Aguarda o posicionamento dos três barcos.
    while barcos != 3:
        
        apagar_matriz()
        
        # Atualiza a posição do cursor e acende o respectivo LED (da matriz) em verde.
        lin, col = selecionar_posicao(lin, col)
        indice_cursor = leds[lin][col]
        matriz[indice_cursor] = (0, 50, 0)
        
        # Atualiza as cores dos LEDs da matriz.
        for i in range(5):
            for j in range(5):
                # Se a posição já tiver sido escolhida,
                if posicoes[i][j] == 1:
                    indice = leds[i][j]
                    # E se o cursor estiver nela,
                    if indice == indice_cursor:
                        # Acende o respectivo LED (da matriz) em vermelho.
                        matriz[indice] = (50, 0, 0) # Vermelho.
                    # Caso contrário,
                    else:
                        # Acende o respectivo LED (da matriz) na cor do jogador.
                        matriz[indice] = cor
        
        # Se o botão C for pressionado e a posição ainda não tiver sido escolhida,
        if estado_C == 0 and posicoes[lin][col] != 1:
            
            estado_C = 1
            
            # Marca o primeiro ponto do barco na matriz e inicia o processo de escolha do segundo ponto.
            posicoes[lin][col] = 1
            ponto = 2
            
            # Acende o primeiro ponto na cor do jogador.
            indice = leds[lin][col]
            matriz[indice] = cor
            
            # Cria uma lista com as posições permitidas para o segundo ponto.            
            possibilidades = []
            
            if lin < 4:
                if posicoes[lin+1][col] != 1:
                    indice = leds[lin+1][col]
                    possibilidades.append(indice)
                        
            if lin > 0:
                if posicoes[lin-1][col] != 1:
                    indice = leds[lin-1][col]
                    possibilidades.append(indice)
                        
            if col < 4:
                if posicoes[lin][col+1] != 1:
                    indice = leds[lin][col+1]
                    possibilidades.append(indice)
                        
            if col > 0:
                if posicoes[lin][col-1] != 1:
                    indice = leds[lin][col-1]
                    possibilidades.append(indice)
            
            # Salva a posição do primeiro ponto.
            lin_esc = lin
            col_esc = col
            
            # Aguarda a posição do segundo ponto ser escolhida.
            while ponto == 2:
                
                # Faz os LEDs das posições permitidas para o segundo ponto acenderem. Objetivo: fazê-los piscar.
                for i in possibilidades:
                    matriz[i] = (0, 50, 0) # Verde.
                
                matriz.write()
                sleep(0.05)
                
                # Faz os LEDs das posições permitidas para o segundo ponto apagarem. Objetivo: fazê-los piscar.
                for i in possibilidades:
                    matriz[i] = (0, 0, 0) # Apagado.
                        
                matriz.write()
                sleep(0.05)
             
                # Lê o valor do eixo X e seleciona a coluna do segundo ponto de acordo.
                x = joystick_x.read_u16()
    
                if x > 55000:
                    col_esc = col-1
                    if col_esc < 0:
                        col_esc = 0
                elif x < 10000:  
                    col_esc = col+1   
                    if col_esc > 4:       
                        col_esc = 4
                
                # Lê o valor do eixo Y e seleciona a linha do segundo ponto de acordo.   
                y = joystick_y.read_u16()
                        
                if y > 55000:       
                    lin_esc = lin+1       
                    if lin_esc > 4:          
                        lin_esc = 4
                elif y < 10000:       
                    lin_esc = lin-1      
                    if lin_esc < 0:         
                        lin_esc = 0
                
                # Verifica se a posição escolhida faz parte das posições permitidas.
                indice = leds[lin_esc][col_esc]
                
                # Se sim,
                if indice in possibilidades:
                    # Finaliza o processo de escolha do segundo ponto, marcando-o na matriz.
                    posicoes[lin_esc][col_esc] = 1
                    barcos += 1
                    ponto = 1
                # Caso contrário,
                else:
                    # Reinicia as variáveis (linha e coluna escolhidas para o segundo ponto).
                    lin_esc = lin
                    col_esc = col
        
        # Se o botão A for pressionado,
        if estado_A == 0:
            
            estado_A = 1
            
            # Reinicia as variáveis, permitindo ao jogador recomeçar o posicionamento dos barcos.
            posicoes = [[0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0]]
            barcos = 0
            ponto = 1
            lin = 2
            col = 2
        
        # Se o botão B for pressionado,
        if estado_B == 0:
            
            estado_B = 1
            
            # Reinicia as variáveis.
            posicoes = [[0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0]]
            barcos = 0
            ponto = 1
            
            # Aguarda o posicionamento dos três barcos.
            while barcos != 3:
            
                # Seleciona aleatoriamente uma posição (linha e coluna).
                lin = random.randint(0, 4)
                col = random.randint(0, 4)
                
                # Se a posição não tiver sido escolhida,
                if posicoes[lin][col] == 0:
                    
                    # Marca o primeiro ponto do barco na matriz e inicia o processo de escolha do segundo ponto.
                    posicoes[lin][col] = 1
                    ponto = 2
                    
                    # Cria uma lista com as posições permitidas para o segundo ponto.
                    possibilidades = []
                    
                    if lin < 4:
                        if posicoes[lin+1][col] != 1:
                            indice = leds[lin+1][col]
                            possibilidades.append(indice)
                            
                    if lin > 0:
                        if posicoes[lin-1][col] != 1:
                            indice = leds[lin-1][col]
                            possibilidades.append(indice)
                                
                    if col < 4:
                        if posicoes[lin][col+1] != 1:
                            indice = leds[lin][col+1]
                            possibilidades.append(indice)
                                
                    if col > 0:
                        if posicoes[lin][col-1] != 1:
                            indice = leds[lin][col-1]
                            possibilidades.append(indice)
                    
                    # Aguarda a posição do segundo ponto ser escolhida.
                    while ponto == 2:
                        
                        # Seleciona aleatoriamente uma das posições permitidas.
                        indice = random.choice(possibilidades)
                        
                        # Se a lista de possibilidades estiver vazia, o que acontece quando dois barcos são posicionados ao lado
                        # de um dos cantos da matriz e o respectivo canto é selecionado como primeiro ponto do terceiro barco,
                        if not possibilidades:
                            
                            # Reinicia a seleção da posição do primeiro ponto do terceiro barco.
                            posicoes[lin][col] = 0
                            ponto = 2
                        
                        # Caso contrário,
                        else:
                            
                            # Finaliza o processo de escolha do segundo ponto, marcando-o na matriz.
                            for i in range(5):
                                for j in range(5):
                                    if leds[i][j] == indice:
                                        lin = i
                                        col = j
                            
                            posicoes[lin][col] = 1
                            barcos += 1
                            ponto = 1                      
        
        matriz.write()
        sleep(0.08)
    
    return posicoes
        
# ----------------------------------------------------------------------------------------------------------------------------------------------

## Atualiza a linha e a coluna do cursor de acordo com a movimentação do joystick.
#
# @param lin Linha da posição do cursor.
# @param col Coluna da posição do cursor.
#
# @return Linha e coluna da posição do cursor atualizadas.

def selecionar_posicao(lin, col):

    # Lê o valor do eixo X e modifica a coluna de acordo.
    x = joystick_x.read_u16()
    
    if x > 55000:       
        col -= 1      
        if col < 0:       
            col = 4
    elif x < 10000:   
        col += 1   
        if col > 4:       
            col = 0
    
    # Lê o valor do eixo Y e modifica a linha de acordo.
    y = joystick_y.read_u16()
            
    if y > 55000:       
        lin += 1       
        if lin > 4:          
            lin = 0
    elif y < 10000:       
        lin -= 1      
        if lin < 0:         
            lin = 4
            
    return lin, col

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Implementa a etapa de revisão e confirmação das posições dos barcos.
#
# Os barcos são apresentados na matriz de LEDs e pede-se ao jogador para confirmar as posições. Se o jogador não estiver satisfeito, ele
# pode pressionar o botão A para recomeçar a etapa de posicionamento. Caso contrário, ele deve pressionar o botão B para continuar.
#
# Note que optar por recomeçar a etapa de posicionamento implica não alterar o estado do sistema.
#
# @param jogador Matriz de barcos do jogador que deve revisar e confirmar as posições.
# @param estado Estado atual do sistema.
#
# @return Novo estado do sistema.

def confirmar_posicoes(jogador, estado): 
    
    global estado_A
    global estado_B
    
    apagar_display()
    display.text("A > VOLTAR", 24, 24, 1)
    display.text("B > CONTINUAR", 12, 36, 1)
    display.show()
    
    # Acende as posições escolhidas para os barcos na cor do jogador.
    apagar_matriz()
    
    for i in range(5):
        for j in range(5):
            if jogador[i][j] == 1:
                indice = leds[i][j]
                matriz[indice] = cor
                
    matriz.write()
    
    # Aguarda a confirmação do jogador, seja para recomeçar o posicionamento (botão A) ou continuar o jogo (botão B).
    while True:
    
        if estado_A == 0:
            estado_A = 1
            return estado # Se o jogador for recomeçar o posicionamento, o estado do sistema não é alterado.
            
        if estado_B == 0:
            estado_B = 1
            return estado+1 # Se o jogador for continuar, o sistema muda de estado.

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Implementa a batalha.
#
# A batalha é constituída pelos ataques de um jogador aos barcos do adversário. Esta função implementa esse processo. Ela é executada até
# o jogador escolher uma posição para atacar. A seleção da posição é feita através do joystick e a escolha pode ser feita por meio de
# qualquer botão (A, B ou C).
#
# As posições atacadas são salvas em uma matriz de ataque no decorrer de partida. Quando o ataque é bem-sucedido, armazena-se o valor 1
# na respectiva posição. Isso indica ao sistema que o LED deve ser aceso na cor do jogador adversário, para indicar que o barco do oponente
# foi atingido. Quando o ataque é mal-sucedido, armazena-se o valor 2. Isso indica ao sistema que o LED deve ser aceso em azul, para
# indicar que a água foi atingida. Sabe-se que o ataque foi bem ou mal-sucedido por meio da comparação da matriz de ataque com a
# matriz de referência do adversário, que contém as posições dos barcos.
#
# Utiliza-se uma variável para armazenar os pontos do jogador. Tal variável é incrementada quando o ataque é bem-sucedido. Do ponto de
# vista do programa, vence aquele cuja pontuação chegar em 6 primeiro, posto que são 3 barcos de 2 posições (3 x 2 = 6).
#
# @param ataque Matriz de ataque do jogador que está atacando.
# @param oponente Matriz de referência do jogador que está sendo atacado.
# @param pontuacao Pontuação do jogador que está atacando.
#
# @return Matriz de ataque e pontuação do atacante atualizadas.

def atacar(ataque, oponente, pontuacao):
    
    global estado_A
    global estado_B
    global estado_C
    global resultado
    
    # Flag da posição de ataque. O valor 1 indica que o ataque a uma posição foi realizado.
    posicao = 0
    # Linha da posição do cursor.
    lin = 2
    # Coluna da posição do cursor.
    col = 2
    
    # Aguarda até o ataque a uma posição ser realizado.
    while posicao != 1:
        
        apagar_matriz()
        
        # Atualiza a posição do cursor e acende o respectivo LED (da matriz) em verde.
        lin, col = selecionar_posicao(lin, col)
        indice_cursor = leds[lin][col]
        matriz[indice_cursor] = (0, 50, 0)
        
        # Atualiza as cores dos LEDs da matriz.
        for i in range(5):
            for j in range(5):
                indice = leds[i][j]
                # Se o elemento da matriz de ataque for igual a 1,
                if ataque[i][j] == 1:
                    # E o cursor estiver na mesma posição desse elemento,
                    if indice == indice_cursor:
                        # Acende o respectivo LED (da matriz) em vermelho.
                        matriz[indice] = (50, 0, 0) # Vermelho.
                    # Caso contrário,
                    else:
                        # Acende o respectivo LED (da matriz) na cor do oponente.
                        matriz[indice] = cor_oponente
                # Se o elemento da matriz de ataque for igual a 2,
                elif ataque[i][j] == 2:
                    # E o cursor estiver na mesma posição desse elemento,
                    if indice == indice_cursor:
                        # Acende o respectivo LED (da matriz) em vermelho.
                        matriz[indice] = (50, 0, 0) # Vermelho.
                    # Caso contrário,
                    else:
                        # Acende o respectivo LED (da matriz) em azul.
                        matriz[indice] = (0, 0, 50) # Azul.
        
        # Se qualquer botão (A, B ou C) for pressionado e a posição ainda não tiver sido atacada,
        if (estado_A == 0 or estado_B == 0 or estado_C == 0) and ataque[lin][col] == 0:
            
            estado_A = estado_B = estado_C = 1
            
            # E se existir um barco do oponente nessa posição (vide matriz de referência),
            if oponente[lin][col] == 1:
                # Marca o ataque como bem-sucedido na matriz de ataque, incrementa a pontuação e habilita o som de acerto.
                ataque[lin][col] = 1
                pontuacao += 1
                resultado = 2
            # Caso contrário,
            else:
                # Marca o ataque como mal-sucedido na matriz de ataque e habilita o som de erro.
                ataque[lin][col] = 2
                resultado = 1
            
            # Encerra o ataque.
            posicao = 1
        
        matriz.write()
        sleep(0.08)
        
    return ataque, pontuacao

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Implementa a etapa de revisão e confirmação do ataque.
#
# As posições atacadas são apresentadas na matriz de LEDs e pede-se ao jogador para confirmar o ataque. Não há a possibilidade de refazer
# o ataque. O jogador pode apenas revisar as posições atacadas, incluindo a última, e confirmar com qualquer botão.
#
# Esta etapa sucede cada ataque, de modo que o jogador possa revisar os erros e acertos e planejar a próxima rodada.
#
# @param ataque Matriz de ataque do jogador que está atacando.

def confirmar_ataque(ataque):
    
    global estado_A
    global estado_B
    global estado_C
    
    apagar_display()
    display.text("CONFIRME", 32, 32, 1)
    display.show()
    
    # Acende as posições atacadas (na cor do oponente se bem-sucedidas e em azul se mal-sucedidas).
    apagar_matriz()
    
    for i in range(5):
        for j in range(5):
            indice = leds[i][j]
            if ataque[i][j] == 1:
                matriz[indice] = cor_oponente
            elif ataque[i][j] == 2:
                matriz[indice] = (0, 0, 50) # Azul.
    
    matriz.write()
    
    # Aguarda a revisão e confirmação do jogador para continuar o jogo.
    while estado_A != 0 and estado_B != 0 and estado_C != 0:
        sleep(0.05)
        
    estado_A = estado_B = estado_C = 1

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Reproduz o som de erro ou acerto durante a batalha.
#
# Esta função é recorrente, com período de 200 ms. O temporizador é responsável por invocá-la. Enquanto a flag resultado é nula,
# o buzzer permanece desligado. Quando a flag recebe o valor 1, o som de erro é reproduzido uma vez. Quando a flag recebe o
# valor 2, o som de acerto é reproduzido uma vez.
#
# Cada som é composto por duas notas. O papel desta função é percorrer as notas e executá-las uma vez por 200 ms (período do
# temporizador) sem interromper o fluxo do programa.
#
# @param timer Temporizador.

def reproduzir(timer):
    
    global resultado
    global k
    
    # Se a flag resultado for nula,
    if resultado == 0:
        
        # Desliga (ou mantém desligado) o buzzer.
        buzzer.duty_u16(0)
    
    # Se a flag resultado for igual a 1,
    elif resultado == 1:
        
        # Percorre a lista de notas do som de erro, emitindo-as por 200 ms (a cada ciclo do temporizador).
        nota = erro[k]
        freq = notas[nota]
        buzzer.freq(freq)
        buzzer.duty_u16(32768)
        
        # Se finalizadas as notas, isto é, se o índice da lista for igual a 1,
        if k == 1:
            # Reinicia as variáveis.
            resultado = 0
            k = 0
        # Caso contrário,
        else:
            # Avança uma posição na lista.
            k += 1
    
    # Se a flag resultado for igual a 2,
    elif resultado == 2:
        
        # Percorre a lista de notas do som de acerto, emitindo-as por 200 ms (a cada ciclo do temporizador).
        nota = acerto[k]
        freq = notas[nota]
        buzzer.freq(freq)
        buzzer.duty_u16(32768)
        
        # Se finalizadas as notas, isto é, se o índice da lista for igual a 1,
        if k == 1:
            # Reinicia as variáveis.
            resultado = 0
            k = 0
        # Caso contrário,
        else:
            # Avança uma posição na lista.
            k += 1

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Rotina de serviço de interrupção do botão A.
#
# Faz o debouncing do botão e habilita a flag que indica uma borda de descida (estado_A = 0). Tal flag é reiniciada (estado_A = 1) durante
# o programa sempre que o sistema reconhece a ocorrência do evento e inicia seu tratamento.
#
# @param nivel Nível lógico do botão A.

def interrupcao_A(nivel):
    
    global estado_A
    
    sleep(0.05)
    
    if not nivel.value():
        estado_A = 0

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Rotina de serviço de interrupção do botão B.
#
# Faz o debouncing do botão e habilita a flag que indica uma borda de descida (estado_B = 0). Tal flag é reiniciada (estado_B = 1) durante
# o programa sempre que o sistema reconhece a ocorrência do evento e inicia seu tratamento.
#
# @param nivel Nível lógico do botão B.

def interrupcao_B(nivel):
    
    global estado_B
    
    sleep(0.05)
    
    if not nivel.value():
        estado_B = 0

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Rotina de serviço de interrupção do botão C.
#
# Faz o debouncing do botão e habilita a flag que indica uma borda de descida (estado_C = 0). Tal flag é reiniciada (estado_C = 1) durante
# o programa sempre que o sistema reconhece a ocorrência do evento e inicia seu tratamento.
#
# @param nivel Nível lógico do botão C.

def interrupcao_C(nivel):
    
    global estado_C
    
    sleep(0.05)
    
    if not nivel.value():
        estado_C = 0

# ----------------------------------------------------------------------------------------------------------------------------------------------

# Objetos e Variáveis

# ----------------------------------------------------------------------------------------------------------------------------------------------

## Objeto que representa a matriz de LEDs, que está conectada à GPIO 7.
matriz = NeoPixel(Pin(7), 25)

## Objeto que implementa a comunicação I2C via software nas GPIOs 2 e 3.
i2c_display = SoftI2C(scl = Pin(3), sda = Pin(2))
## Objeto que representa o display OLED, cuja comunicação com o microcontrolador é feita via protocolo I2C nas GPIOs 2 e 3.
display = SSD1306_I2C(128, 64, i2c_display)

## Objeto que representa o botão A, que está conectado à GPIO 5 com resistor de pull-up.
botao_A = Pin(5, Pin.IN, Pin.PULL_UP)
## Objeto que representa o botão B, que está conectado à GPIO 6 com resistor de pull-up.
botao_B = Pin(6, Pin.IN, Pin.PULL_UP)
## Objeto que representa o botão C, que está conectado à GPIO 10 com resistor de pull-up.
botao_C = Pin(10, Pin.IN, Pin.PULL_UP)

# Configura a interrupção de borda de descida para o botão A.
botao_A.irq(interrupcao_A, Pin.IRQ_FALLING)
# Configura a interrupção de borda de descida para o botão B.
botao_B.irq(interrupcao_B, Pin.IRQ_FALLING)
# Configura a interrupção de borda de descida para o botão C.
botao_C.irq(interrupcao_C, Pin.IRQ_FALLING)

## Flag da borda de descida do botão A (sem borda = 1; com borda = 0).
estado_A = 1
## Flag da borda de descida do botão B (sem borda = 1; com borda = 0).
estado_B = 1
## Flag da borda de descida do botão C (sem borda = 1; com borda = 0).
estado_C = 1

## Objeto que representa o LED vermelho do LED RGB, que está conectado à GPIO 13 e será acionado via PWM.
led_vermelho = PWM(Pin(13))
## Objeto que representa o LED verde do LED RGB, que está conectado à GPIO 11 e será acionado via PWM.
led_verde = PWM(Pin(11))
## Objeto que representa o LED azul do LED RGB, que está conectado à GPIO 12 e será acionado via PWM.
led_azul = PWM(Pin(12))

# Configura a frequência do PWM do LED vermelho.
led_vermelho.freq(1000)
# Configura a frequência do PWM do LED verde.
led_verde.freq(1000)
# Configura a frequência do PWM do LED azul.
led_azul.freq(1000)

## Objeto que representa o eixo X do joystick, que está conectado à GPIO 27 e será lido via ADC.
joystick_x = ADC(Pin(27))
## Objeto que representa o eixo Y do joystick, que está conectado à GPIO 26 e será lido via ADC.
joystick_y = ADC(Pin(26))

## Objeto que representa o temporizador, cujo período é de 200 ms e a rotina de serviço de interrupção é a função "reproduzir".
timer = Timer(period = 200, mode = Timer.PERIODIC, callback = reproduzir)

## Objeto que representa o buzzer, que está conectado à GPIO 21 e será acionado via PWM.
buzzer = PWM(Pin(21))

## Dicionário com as notas (e frequências) que compõem os sons de erro e acerto.
notas = {'C4': 262, 'G4': 392, 'D5': 587, 'E5': 659}

## Lista com as notas que compõem o som de acerto.
acerto = ['D5', 'E5']

## Lista com as notas que compõem o som de erro.
erro = ['G4', 'C4']

## Flag que indica o som a ser reproduzido.
resultado = 0

## Índice das listas de sons.
k = 0

## Estado do sistema.
#
# - Estado 0: introdução.
# - Estado 1: posicionamento dos barcos do jogador A (amarelo).
# - Estado 2: posicionamento dos barcos do jogador B (roxo).
# - Estado 3: ataque do jogador A (amarelo).
# - Estado 4: ataque do jogador B (roxo).
# - Estado 5: anúncio do vencedor.
estado = 0

## Tupla com o código da cor RGB do jogador.
cor = (0, 0, 0)

## Tupla com o código da cor RGB do oponente.
cor_oponente = (0, 0, 0)

## Nome do vencedor.
vencedor = "JOGADOR X"

## Matriz com as posições dos LEDs da matriz.
leds = [[24, 23, 22, 21, 20], [15, 16, 17, 18, 19], [14, 13, 12, 11, 10], [5, 6, 7, 8, 9], [4, 3, 2, 1, 0]]

# ----------------------------------------------------------------------------------------------------------------------------------------------

# Fluxo Principal

# ----------------------------------------------------------------------------------------------------------------------------------------------

# Executa a rotina de introdução uma vez.
introducao()

# Executa a máquina de estados do sistema.
while True:
    
    # Se o sistema estiver no estado 0,
    if estado == 0:
        
        led(0, 0, 0)
        logotipo(50, 50, 50)
        
        apagar_display()
        display.text("PRESSIONE", 28, 20, 1)
        display.text("QUALQUER", 32, 32, 1)
        display.text("BOTAO", 44, 44, 1)
        display.show()
        
        # Aguarda os jogadores pressionarem qualquer botão (A, B ou C) para continuar.
        while estado_A != 0 and estado_B != 0 and estado_C != 0:
            sleep(0.05)
        
        estado_A = estado_B = estado_C = 1
        
        # Avança para a etapa de posicionamento dos barcos.
        estado = 1
    
    # Se o sistema estiver no estado 1,
    elif estado == 1:
        
        # Acende o display e o LED RGB para indicar o jogador A (amarelo).
        apagar_display()
        display.text("JOGADOR A", 28, 24, 1)
        display.text("(AMARELO)", 28, 36, 1)
        display.show()
        
        led(50, 50, 0) # Amarelo.
        cor = (50, 50, 0) # Amarelo.
        
        # Coleta as posições dos barcos do jogador A.
        ## Matriz de referência com as posições dos barcos do jogador A.
        jogador_A = posicoes_dos_barcos()

        # Solicita a revisão e a confirmação das posições para o jogador A.
        estado = confirmar_posicoes(jogador_A, estado)
    
    # Se o sistema estiver no estado 2,
    elif estado == 2:
        
        # Acende o display e o LED RGB para indicar o jogador B (roxo).
        apagar_display()
        display.text("JOGADOR B", 28, 24, 1)
        display.text("(ROXO)", 40, 36, 1)
        display.show()
        
        led(30, 0, 90) # Roxo.
        cor = (30, 0, 90) # Roxo.
        
        # Coleta as posições dos barcos do jogador B.
        ## Matriz de referência com as posições dos barcos do jogador B.
        jogador_B = posicoes_dos_barcos()
        
        # Solicita a revisão e a confirmação das posições para o jogador B.
        estado = confirmar_posicoes(jogador_B, estado)
        
        ## Matriz de ataque do jogador A.
        ataque_A = [[0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0]]
        ## Pontuação do jogador A.
        pontuacao_A = 0
        
        ## Matriz de ataque do jogador B.
        ataque_B = [[0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0], [0, 0, 0, 0, 0]]
        ## Pontuação do jogador B.
        pontuacao_B = 0
    
    # Se o sistema estiver no estado 3,
    elif estado == 3:
        
        # Acende o display e o LED RGB para indicar o jogador A (amarelo).
        apagar_display()
        display.text("JOGADOR A", 28, 24, 1)
        display.text("(AMARELO)", 28, 36, 1)
        display.show()
        
        led(50, 50, 0) # Amarelo.
        cor_oponente = (30, 0, 90) # Roxo.
        
        # Atualiza a matriz de ataque e a pontuação do jogador A de acordo com a posição atacada.
        ataque_A, pontuacao_A = atacar(ataque_A, jogador_B, pontuacao_A)
        
        # Solicita a revisão e a confirmação do ataque para o jogador A.
        confirmar_ataque(ataque_A)
        
        # Se a pontuação do jogador A for igual a 6,
        if pontuacao_A == 6:
            # Avança para o estado 5 para anunciar o vencedor.
            vencedor = "JOGADOR A"
            cor = (50, 50, 0)
            estado = 5
        # Caso contrário,
        else:
            # Avança para o estado 4. É a vez do jogador B atacar.
            estado = 4
    
    # Se o sistema estiver no estado 4,
    elif estado == 4:
        
        # Acende o display e o LED RGB para indicar o jogador B (roxo).
        apagar_display()
        display.text("JOGADOR B", 28, 24, 1)
        display.text("(ROXO)", 40, 36, 1)
        display.show()
        
        led(30, 0, 90) # Roxo.
        cor_oponente = (50, 50, 0) # Amarelo.
        
        # Atualiza a matriz de ataque e a pontuação do jogador B de acordo com a posição atacada.
        ataque_B, pontuacao_B = atacar(ataque_B, jogador_A, pontuacao_B)
        
        # Solicita a revisão e a confirmação do ataque para o jogador B.
        confirmar_ataque(ataque_B)
        
        # Se a pontuação do jogador B for igual a 6,
        if pontuacao_B == 6:
            # Avança para o estado 5 para anunciar o vencedor.
            vencedor = "JOGADOR B"
            cor = (30, 0, 90)
            estado = 5
        # Caso contrário,
        else:
            # Retorna para o estado 3. É a vez do jogador A.
            estado = 3
    
    # Se o sistema estiver no estado 5,
    elif estado == 5:
        
        # Acende o display, o LED RGB e a matriz de LEDs para indicar o vencedor.
        apagar_display()
        display.text("VENCEDOR", 32, 24, 1)
        display.text(vencedor, 28, 36, 1)
        display.show()
        
        led(cor[0], cor[1], cor[2])
        
        apagar_matriz()
        logotipo(cor[0], cor[1], cor[2])
        
        # Aguarda os jogadores pressionarem qualquer botão para reiniciar o jogo.
        while estado_A != 0 and estado_B != 0 and estado_C != 0:
            sleep(0.05)
        
        estado_A = estado_B = estado_C = 1
        
        # Reinicia o jogo.
        estado = 0