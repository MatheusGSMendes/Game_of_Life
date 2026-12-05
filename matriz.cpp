#include <iostream>
#include "jogo.h"
#include <fstream>
#include <string>
#include <chrono>
#include <thread>

using namespace std;

void inicializarMundoVazio(Mundo &m)
{
    m.linhas = 0;
    m.colunas = 0;
    m.geracaoAtual = 0;

    for (int i = 0; i < MAX_LINHAS; i++)
    {
        for (int j = 0; j < MAX_COLUNAS; j++)
        {
            m.matAtual[i][j] = '.';
            m.matProxima[i][j] = '.';
        }
    }
}

// Carrega a configuração inicial a partir de "mapa_inicial.txt"
bool carregarMapaInicial(const char nomeArquivo[], Mundo &m)
{
    // abrir arquivo
    ifstream arquivo(nomeArquivo);
    // Tratamento de exceção
    if (!arquivo.is_open())
    {
        cout << "Não foi possível abrir o arquivo. \n";
        return false;
    }

    // limpa tudo antes de preencher
    inicializarMundoVazio(m);

    // variável para armazenar o conteúdo da linha lida
    string linha;
    int l = 0;
    // loop para ler todo o arquivo linha por linha
    while (getline(arquivo, linha) && l < MAX_LINHAS)
    {
        // remover o '\r' do final da string
        if (!linha.empty() && linha.back() == '\r')
        {
            linha.pop_back();
        }

        // linha.length significa quantos caracteres possui naquela linha, o mesmo que dizer quantas colunas possui
        if (linha.length() > m.colunas)
        {
            m.colunas = linha.length();
        }

        // percorrer cada caractere da linha lida
        for (int c = 0; c < linha.length() && c < MAX_COLUNAS; c++)
        {
            m.matAtual[l][c] = linha[c];
        }
        // proxima linha da matriz
        l++;
    }
    m.linhas = l;
    arquivo.close();
    return true;
}

void imprimirMundo(const Mundo &m)
{
    cout << "Geração: " << m.geracaoAtual << endl;

    for (int i = 0; i < m.linhas; i++)
    {
        for (int j = 0; j < m.colunas; j++)
        {
            cout << m.matAtual[i][j] << " ";
        }
        cout << endl;
    }
    cout << "----------------------" << endl;
}

// transfere a próx. geração calculada para a matriz atual
void copiarProximaParaAtual(Mundo &m)
{
    for (int i = 0; i < m.linhas; i++)
    {
        for (int j = 0; j < m.colunas; j++)
        {
            // percorre a matriz e matAtual na posição ixj recebe o conteúdo de matProx na posição ixj
            m.matAtual[i][j] = m.matProxima[i][j];
        }
    }
    // incrementa o contador de gerações
    m.geracaoAtual++;
}

int contarVizinhosVivos(const Mundo &m, int l, int c)
{
    // contador para o número de vizinhos vivos
    int vizinhosVivos = 0;

    // laço que irá passar pelos 8 vizinhos
    /*  | c-1 |    c   | c+1
    l-1 |
      l |      (celula)
    l+1 |
    */
    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {
            // ignorar a própria célula
            if (i == 0 && j == 0)
            {
                continue;
            }

            int vizinhoLinha = l + i;
            int vizinhoColuna = c + j;

            // verificar se a posição está dentro dos limites da matriz
            if (vizinhoLinha >= 0 && vizinhoLinha < m.linhas && vizinhoColuna >= 0 && vizinhoColuna < m.colunas)
            {

                // se for uma célula viva, incrementar
                if (m.matAtual[vizinhoLinha][vizinhoColuna] == '0')
                {
                    vizinhosVivos++;
                }
            }
            // senão, tratar como morta
        }
    }
    return vizinhosVivos;
}

// aplicação das regras de evolução
void evoluirGeracao(Mundo &m)
{
    for (int l = 0; l < m.linhas; l++)
    {
        for (int c = 0; c < m.colunas; c++)
        {

            // variável que vai armazenar o número de vizinhos vivos de uma célula
            int vizinhos = contarVizinhosVivos(m, l, c);

            // REGRAS PARA CÉLULAS VIVAS ('0')
            if (m.matAtual[l][c] == '0')
            {
                // Uma célula viva com menos de dois OU mais de três vizinhos vivos morre
                if (vizinhos < 2 || vizinhos > 3)
                {
                    m.matProxima[l][c] = '.';
                }
                // Uma célula viva com dois ou três vizinhos vivos permanece viva
                else
                {
                    m.matProxima[l][c] = '0';
                }
                // REGRAS PARA CELULAS MORTAS('.')
            }
            else
            {
                // Uma célula morta com exatamente três vizinhos vivos torna-se viva
                if (vizinhos == 3)
                {
                    m.matProxima[l][c] = '0';
                }
                else
                {
                    // continua morta
                    m.matProxima[l][c] = '.';
                }
            }
        }
    }
    // após realizar os cálculos de cada célula, copiar matProxima p/ matAtual e incrementar geracaoAtual
    copiarProximaParaAtual(m);
}

void numeroGeracoes(Mundo &m, int nGeracoes)
{
    for (int i = 0; i < nGeracoes; i++)
    {
        // faz os cálculos de cada célula e manipula as matrizes
        evoluirGeracao(m);
        // exibe o mapa da geração após as alterações
        imprimirMundo(m);

        // pausa de 500ms entre as gerações
        this_thread::sleep_for(chrono::milliseconds(700));
    }
}