#include <iostream>
#include "jogo.h"

using namespace std;

int main(){
    //variável do tipo struct Mundo
    Mundo mundoJogo;

    //inicializar os campos vazios
    inicializarMundoVazio(mundoJogo);

    if(carregarMapaInicial("mapa_inicial.txt", mundoJogo)){
        cout << "[SUCESSO] Mapa inicial carregado!" << endl;
        cout << "===============================" << endl;
        cout << "        JOGO DA VIDA " << endl;
        cout << "===============================" << endl;
        imprimirMundo(mundoJogo);

        //variável para armazenar o número de gerações a ser executada
        int nGeracoes;

        cout << "Digite o número de gerações que deseja simular: ";
        cin >> nGeracoes;

        //chama a função de repetição
        numeroGeracoes(mundoJogo, nGeracoes); 

    } else { 
        cout << "[FALHA] Não foi possível carregar a simulação." << endl; 
        return 1; // Retorna código de erro
    }
    return 0;
}