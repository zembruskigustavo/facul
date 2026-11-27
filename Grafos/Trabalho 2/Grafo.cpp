#include "Grafo.h"
#include "Aresta.h"
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

Grafo::Grafo(int num_vertices){

    if (num_vertices<=0){
        throw(invalid_argument("Erro no construtor Grafo(int): O número de vértices "
            + to_string(num_vertices) + " eh invalido!"));
    }

    matriz_adj_.resize(num_vertices);
    for (int i = 0; i < num_vertices; i++) {
        matriz_adj_[i].resize(num_vertices, 0); //0 em tudo: grafo sem nenhuma aresta
    }

    num_vertices_ = num_vertices;
    num_arestas_ = 0;

}

int Grafo::num_vertices(){
    return num_vertices_;
}

int Grafo::num_arestas(){
    return num_arestas_;
}

bool Grafo::tem_aresta(Aresta e){
    if (matriz_adj_[e.v1][e.v2] == 1){
        return true;
    }
    return false;
}

void Grafo::insere_aresta(Aresta e){
    if (!tem_aresta(e) && (e.v1 != e.v2)){
        matriz_adj_[e.v1][e.v2] = 1;
        matriz_adj_[e.v2][e.v1] = 1;
        num_arestas_++;
    }
}

void Grafo::remove_aresta(Aresta e){

    if (tem_aresta(e)){
        matriz_adj_[e.v1][e.v2] = 0;
        matriz_adj_[e.v2][e.v1] = 0;
        num_arestas_--;
    }
}

void Grafo::imprime(){
    cout << "Grafo: \n";
    for (int i = 0; i < num_vertices_; i++) {
        cout << i << ": ";
        for (int j = 0; j < num_vertices_; j++) {
            if (matriz_adj_[i][j] == 1) {
                cout << j << " ";
            }
        }
        cout << "\n";
    }
}



////////////////////adição
int Grafo::vertice_max_grau_nao_marcado(vector<bool> marcados){

    int melhor = -1;       //vértice escolhido até agora
    int melhor_grau = -1;  //grau não marcado dele

    for (int v = 0; v < num_vertices_; v++){

        if (marcados[v]){  
            continue;
        }

        //grau não marcado p/ saber quantos vizinhos de v ainda não estão marcados
        int grau_nao_marcado = 0;
        for (int u = 0; u < num_vertices_; u++){
            if (matriz_adj_[v][u] == 1 && !marcados[u]){
                grau_nao_marcado++;
            }
        }

        //'>' (e nao '>=') faz o empate ficar com o primeiro encontrado = menor indice
        if (grau_nao_marcado > melhor_grau){
            melhor_grau = grau_nao_marcado;
            melhor = v;
        }
    }
    return melhor;
}

vector<int> Grafo::influenciadores_a_contratar(){

    vector<bool> marcados(num_vertices_, false);  //ninguem comeca marcado
    vector<int> S;                                //conjunto de influenciadores
    int nao_marcados = num_vertices_;             //quantos ainda faltam marcar

    while (nao_marcados > 0){

        int v = vertice_max_grau_nao_marcado(marcados);
        S.push_back(v);

        
        marcados[v] = true;
        nao_marcados--;

        //marca os vizinhos de v que ainda não estavam marcados
        for (int u = 0; u < num_vertices_; u++){
            if (matriz_adj_[v][u] == 1 && !marcados[u]){
                marcados[u] = true;
                nao_marcados--;
            }
        }
    }

    //a saída precisa estar em ordem crescente
    for (int i = 0; i < (int) S.size(); i++){
        for (int j = i + 1; j < (int) S.size(); j++){
            if (S[j] < S[i]){
                int aux = S[i];
                S[i] = S[j];
                S[j] = aux;
            }
        }
    }

    return S;
}