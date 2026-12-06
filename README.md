# Game_of_Life
Trabalho de final de período feito em grupo com a finalidade de colocar em prática todos os conhecimentos adquiridos até o momento.

# JOGO DA VIDA (GAME OF LIFE) - C++

## Integrantes
- Ariel Campos Dionízio (202676037)
- Leonardo Vieira Souza (202676040)
- Matheus Guilherme da Silva Mendes (202676026)

---

## Descrição da Proposta
Trabalho prático da disciplina de Algoritmos focado na implementação do autômato celular *Game of Life*, proposto por John Conway, utilizando uma matriz, na qual cada posição corresponde a uma célula viva ou morta, para representar o mundo e aplicando as regras de evolução populacional a cada geração.

---

## Funcionalidades Implementadas
* **Estrutura de Dados Modular**: utilização de `struct Mundo` com matrizes bidimensionais para armazenamento de estados.
* **Leitura Flexível de Arquivos**: carregamento dinâmico de mapas (`.txt`) com remoção automática da quebra de linha do Windows (`\r`).
* **Matrizes Duplas**: atualização simultânea das células utilizando `matAtual` para leitura e `matProxima` para cálculo da próxima geração.
* **Tratamento de Fronteiras**: verificação de limites da matriz, tratando posições externas como células mortas.
* **Interface Interativa**: seleção de mapas usando uma matriz de `char` clássica e temporização com `<chrono>` e `<thread>`.
* **Validação de Entradas**: tanto a escolha do mapa quanto o número de gerações usam um laço `do-while` com a flag `valido`, que só é verdadeira se a leitura do `cin` funcionou, se não sobrou texto após o número (`cin.peek() == '\n'`) e se o valor está na faixa permitida.

---

## Validação dos Casos de Teste
### Casos Usuais
* **Mapa 1(`mapa_inicial.txt`)**: Oscilador *Blinker* (linha de 3 células). Deve alternar entre vertical e horizontal a cada geração.
<img width="607" height="950" alt="Captura de tela 2026-12-04 171016" src="https://github.com/user-attachments/assets/5c6eb39b-db15-41f4-9ac4-68560a780893" />

* **Mapa 2(`mapa_2.txt`)**: *Star*. Alterna entre três formas.
<img width="462" height="837" alt="image" src="https://github.com/user-attachments/assets/b417c7ad-fc2c-46d9-acb0-bea49d713b13" />
<img width="296" height="776" alt="image" src="https://github.com/user-attachments/assets/c700b15a-358e-4577-90d1-f61f7bacfbf7" />


* **Mapa 3(`mapa_3.txt`)**: *Glider* Spaceship. Se move em sentido diagonal pela matriz.
<img width="512" height="878" alt="image" src="https://github.com/user-attachments/assets/a943c42c-11c1-42e8-946a-8b72a98de3e6" />
<img width="368" height="817" alt="image" src="https://github.com/user-attachments/assets/c7d6a12e-272a-4871-ae1d-79ae343c1771" />


### Casos de Fronteira
* Células vivas nas posições `(0, 0)`, `(0, colunas-1)`, `(linhas-1, 0)` ou `(linhas-1, colunas-1)`.
<img width="355" height="270" alt="Captura de tela 2026-12-01 192802" src="https://github.com/user-attachments/assets/672c45af-2bae-479a-a940-a180babe297c" />

* **Validação**: a função `contarVizinhosVivos` não pode dar erro de memória (*Segmentation Fault*)ao tentar acessar índices negativos (`-1`) ou superiores ao limite `(>= m.linhas)`.
<img width="1150" height="817" alt="Captura de tela 2026-12-01 184500" src="https://github.com/user-attachments/assets/35128ed8-ca26-447e-b183-a04f31332b2d" />


### Tratamento de Exceções
* **Arquivo inexistente**: digitar o caminho de um arquivo que não existe. A função `carregarMapaInicial` deve retornar `false` e exibir a mensagem de erro tratada.
<img width="673" height="271" alt="image" src="https://github.com/user-attachments/assets/d0c3a218-2079-41f0-b814-93e1d6fb6d1a" />

* **Entrada inválida no menu**: digitar uma opção diferente de 1, 2 ou 3, letras, texto ou número seguido de lixo (ex.: `2abc`). O laço `do-while` com a flag `valido` deve exibir a mensagem de erro e solicitar a entrada novamente.
<img width="378" height="591" alt="image" src="https://github.com/user-attachments/assets/3dee2b30-075d-4e1f-a5e3-b78fdc38b1e7" />

* **Número de gerações inválido**: digitar letras, texto (ex.: `aa`), número seguido de lixo (ex.: `5abc`), decimal (ex.: `3.5`), negativo ou `0`. O laço `do-while` com a flag `valido` deve exibir a mensagem de erro e solicitar a entrada novamente, sem iniciar a simulação.
<img width="589" height="558" alt="image" src="https://github.com/user-attachments/assets/6a31ef7a-28ef-4ce4-b6f8-df4a72fe68ec" />


## Instruções de Compilação e Execução
O programa segue o padrão *C++*.

### Compilação (via Terminal / G++)
```
g++ main.cpp matriz.cpp -o jogo_da_vida
```

### Execução
```
./jogo_da_vida
```

