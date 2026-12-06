#include <iostream>
#include "jogo.h"

using namespace std;

int main()
{
    // variável do tipo struct Mundo
    Mundo mundoJogo;

    // inicializar os campos vazios
    inicializarMundoVazio(mundoJogo);

    cout << "===============================" << endl;
    cout << "        JOGO DA VIDA " << endl;
    cout << "===============================" << endl;

    int opMapa = 0;

    // variável que será usada para verificar se a escolha do mapa e do num. de gerações é valida
    bool valido;

    // repetir a pergunta até o usuário informar uma opção válida
    do
    {
        cout << "Selecione um mapa para a simulação: " << endl;
        cout << "1. Mapa 1: Blinker (5x5)" << endl;
        cout << "2. Mapa 2: Star (15x15)" << endl;
        cout << "3. Mapa 3: Glider (10x17)" << endl;
        cout << "Opção: ";

        cin >> opMapa;

        valido = !cin.fail() && cin.peek() == '\n' && (opMapa >= 1 && opMapa <= 3);

        // caso o usuário informe um caractere inválido
        if (cin.fail())
        {
            cin.clear(); // reseta o estado de erro
        }
        cin.ignore(10000, '\n'); // descarta a linha inteira até o ENTER

        if (!valido)
        {
            cout << "\nOpção inválida! Escolha 1, 2 ou 3" << endl;
            cout << "===============================\n"
                 << endl;
        }

    } while (!valido);

    // matriz de char para armazenar os nomes dos arquivos
    char listaArquivos[3][20] = {
        "mapa_inicial.txt", // posição 0
        "mapa_2.txt",       // ... 1
        "mapa_3.txt"        // ... 2
    };

    //"opMapa-1" representa o índice correto onde está o nome do arquivo
    if (carregarMapaInicial(listaArquivos[opMapa - 1], mundoJogo))
    {
        cout << "\n[SUCESSO] Mapa inicial carregado!" << endl;

        imprimirMundo(mundoJogo);

        // variável para armazenar o número de gerações a ser executada
        int nGeracoes = 0;

        // laço para prevenir número de gerações inválidos
        do
        {
            cout << "Digite o número de gerações que deseja simular: ";
            cin >> nGeracoes;

            // válido = leu um número, sem lixo depois dele, e maior que zero
            valido = !cin.fail() && cin.peek() == '\n' && nGeracoes > 0;

            if (cin.fail())
            {
                cin.clear(); // reseta o estado de erro
            }
            cin.ignore(10000, '\n'); // descarta o resto da linha (sempre)

            if (!valido)
            {
                cout << "\nINFORME UM VALOR VÁLIDO PARA A SIMULAÇÃO" << endl;
                cout << "===============================\n"
                     << endl;
            }

        } while (!valido);

        // chama a função de repetição
        numeroGeracoes(mundoJogo, nGeracoes);

        cout << "Simulação concluída!" << endl;
    }
    else
    {
        cout << "[FALHA] Não foi possível carregar a simulação." << endl;
        return 1; // Retorna código de erro
    }
    return 0;
}