#ifndef UTILS_HPP
#define UTILS_HPP

#include <vector>
using namespace std;

struct Item {
    int peso;
    int valor;
};

struct Instancia {
    int n;
    int Q;
    vector<Item> itens;
};

Instancia gerarInstanciaMochila(int n, int Q, int minPeso, int maxPeso, int minValor, int maxValor);
void salvarInstancia(const Instancia &inst, int id);

void gerarTestes();

#endif