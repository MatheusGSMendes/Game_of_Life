#define MAX_LINHAS 100
#define MAX_COLUNAS 100
#include <fstream>
#include <string>
#include <chrono>
#include <thread>

// definição da estrutura do jogo
struct Mundo
{
    char matAtual[MAX_LINHAS][MAX_COLUNAS];
    char matProxima[MAX_LINHAS][MAX_COLUNAS];
    int linhas;
    int colunas;
    int geracaoAtual;
};

// funções
//"zerar" todas as informações
void inicializarMundoVazio(Mundo &m);
// carregar o mapa a partir do arquivo .txt
bool carregarMapaInicial(const char nomeArquivo[], Mundo &m);
// realizar a impressão no terminal
void imprimirMundo(const Mundo &m);
// após as alterações, passar "matProx" para "matAtual"
void copiarProximaParaAtual(Mundo &m);
// realizar contagem de vizinhos vivos
int contarVizinhosVivos(const Mundo &m, int l, int c);
// inicio dos cálculos geracionais
void evoluirGeracao(Mundo &m);
// persistir o programa de acordo com o número de gerações que o usuário simular
void numeroGeracoes(Mundo &m, int nGeracoes);