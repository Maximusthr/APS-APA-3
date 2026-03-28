#include "../Headers/utils.hpp"
#include <iostream>
#include <random>
#include <chrono>
#include <fstream>
#include <filesystem>
#include <string>

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

Instancia gerarInstanciaMochila(int n, int Q, int minPeso, int maxPeso, int minValor, int maxValor) {
    Instancia inst;
    inst.n = n;
    inst.Q = Q;
    inst.itens.resize(n);
    
    uniform_int_distribution<int> distPeso(minPeso, maxPeso);
    uniform_int_distribution<int> distValor(minValor, maxValor);
    
    for (int i = 0; i < n; i++) {
        inst.itens[i].peso = distPeso(rng);
        inst.itens[i].valor = distValor(rng);
    }
    
    return inst;
}

void salvarInstancia(const Instancia &inst, int id) {
    filesystem::create_directories("Instancias");

    string nomeArquivo = "Instancias/instancia_" + to_string(id) + "_n" + to_string(inst.n) + "_Q" + to_string(inst.Q) + ".txt";
    ofstream out(nomeArquivo);
    
    if (out.is_open()) {
        out << inst.n << " " << inst.Q << "\n";
        
        for (const auto &item : inst.itens) {
            out << item.peso << " " << item.valor << "\n";
        }
        
        out.close();
        cout << "Arquivo gerado: " << nomeArquivo << endl;
    } else {
        cerr << "Erro ao criar o arquivo: " << nomeArquivo << endl;
    }
}

void gerarTestes() {
    vector<vector<int>> parametros = {
        {20, 10, 1, 10, 1, 1000},
        {50, 30, 1, 30, 1, 1000},
        {100, 30, 1, 30, 1, 1000},
        {200, 50, 1, 50, 1, 1000},
        {500, 10, 1, 10, 1, 1000},
        {500, 100, 1, 100, 1, 1000},
        {1000, 50, 1, 50, 1, 1000},
        {10000, 100, 1, 100, 1, 1000},
        {500000, 100, 1, 100, 1, 1000}
    };

    cout << "Gerando casos de teste para o Problema da Mochila 0-1...\n";
    cout << "------------------------------------------------------\n";

    for (int i = 0; i < (int)parametros.size(); i++) {
        Instancia inst = gerarInstanciaMochila(
            parametros[i][0], parametros[i][1], parametros[i][2], 
            parametros[i][3], parametros[i][4], parametros[i][5]
        );
        salvarInstancia(inst, i + 1);
    }

    cout << "------------------------------------------------------\n";
    cout << "Todos os casos de teste foram gerados com sucesso!\n\n";
}
