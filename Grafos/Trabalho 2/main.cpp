#include "Grafo.h"
#include "Aresta.h"
#include <iostream>
#include <vector>

using namespace std;

//imprime no formato "tamanho: v1 v2 v3"
void imprime_conjunto(vector<int> S){
    cout << S.size() << ":";
    for (int i = 0; i < (int) S.size(); i++){
        cout << " " << S[i];
    }
    cout << endl;
}

int main() {
    try {
        int P, C;
        cin >> P >> C;
        Grafo g(P);

        //construir o grafo: cada conexão vira uma aresta
        for (int i = 0; i < C; i++){
            int x, y;
            cin >> x >> y;
            g.insere_aresta(Aresta(x, y));
        }

        g.imprime();

        //conjunto S antes da primeira remoção
        cout << "conjunto S antes da primeira remocao: ";
        imprime_conjunto(g.influenciadores_a_contratar());

        //remoções: depois de cada uma, calcula e imprime S de novo
         int O;
        cin >> O;
        for (int i = 0; i < O; i++){
            int x, y;
            cin >> x >> y;
            g.remove_aresta(Aresta(x, y));
            cout << "conjunto S apos a remocao da aresta " << i+1 << ": ";
            imprime_conjunto(g.influenciadores_a_contratar());
        }
    }
    catch (const exception &e) {
        cerr << "exception: " << e.what() << "\n";
    }

    return 0;
}