#include <iostream>
#include "jogo.h"

using namespace std;

int main(){
    //variável do tipo struct Mundo
    Mundo mundoJogo;

    int nGeracoes;

    //inicializar os campos vazios
    inicializarMundoVazio(mundoJogo);

    if(carregarMapaInicial("mapa_inicial.txt", mundoJogo)){
        cout << "[SUCESSO] Mapa inicial carregado!" << endl; 
        //cout << "Dimensões detectadas: " << mundoJogo.linhas << " linhas x " 
        //<< mundoJogo.colunas << " colunas." << endl; 
        imprimirMundo(mundoJogo);

        //teste de execução das gerações após aplicação das regras
        cin.get();
        evoluirGeracao(mundoJogo);
        imprimirMundo(mundoJogo);

        cin.get();
        evoluirGeracao(mundoJogo);
        imprimirMundo(mundoJogo);

        /*//teste da contagem de vizinhos vivos em diferentes posições da matriz
        cout << "Vizinhos vivos na posição (0, 0): ";
        cout << contarVizinhosVivos(mundoJogo, 0, 0) << endl;

        cout << "Vizinhos vivos na posição (2, 2): ";
        cout << contarVizinhosVivos(mundoJogo, 2, 2) << endl;

        cout << "Vizinhos vivos na posição (1, 2): ";
        cout << contarVizinhosVivos(mundoJogo, 1, 2) << endl;
        */

        /*//teste da manipulação de matrizes duplas + função que passa os dados de uma matriz pra outra
        for(int i = 0; i < mundoJogo.linhas; i++){
            for(int j = 0; j < mundoJogo.colunas; j++){
                if(mundoJogo.matAtual[i][j] == '0'){
                    mundoJogo.matProxima[i][j] = '.';
                }else{
                    mundoJogo.matProxima[i][j] = '0';
                }
            }
        }

        copiarProximaParaAtual(mundoJogo);

        imprimirMundo(mundoJogo);
        */

    } else { 
        cout << "[FALHA] Não foi possível carregar a simulação." << endl; 
        return 1; // Retorna código de erro }
    }

    return 0;
}