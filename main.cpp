#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>

#include "Headers/utils.hpp"
#include "Headers/guloso.hpp"
#include "Headers/bottom_up.hpp"
#include "Headers/forca_bruta.hpp"

template <typename Func>
double runExperiments(Func Mochila, int W, vector<int> &valor, vector<int> &peso, int &maxValor, int runs = 10) {
    double totalTime = 0.0;

    for (int i = 0; i < runs; i++) {
        auto start = chrono::high_resolution_clock::now();
        maxValor = Mochila(W, valor, peso);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> duration = end - start;
        totalTime += duration.count();
    }

    return totalTime / runs;
}

void testarInstancia(const string& nomeArquivo) {
    ifstream inFile(nomeArquivo);
    
    if (!inFile.is_open()) {
        cerr << "Arquivo " << nomeArquivo << " nao encontrado!\n";
        return;
    }

    int n, w;
    inFile >> n >> w;

    vector<int> valor(n), peso(n);
    for (int i = 0; i < n; i++) {
        inFile >> peso[i] >> valor[i];
    }
    
    inFile.close();

    cout << "============================================================\n";
    cout << "Instancia: " << nomeArquivo << " | Capacidade: " << w << " | Itens: " << n << "\n";
    cout << "------------------------------------------------------------\n";
    
    cout << fixed << setprecision(6);

    int ansGuloso = 0, ansBottomUp = 0, ansForcaBruta = 0;

    double timeGuloso = runExperiments(solveGuloso, w, valor, peso, ansGuloso, 10);
    cout << "Guloso             | Resultado: " << ansGuloso << "\t| Tempo Medio: " << timeGuloso << " s\n";

    double timeBottomUp = runExperiments(solveBottomUp, w, valor, peso, ansBottomUp, 10);
    cout << "Bottom Up     | Resultado: " << ansBottomUp << "\t| Tempo Medio: " << timeBottomUp << " s\n";

    if (n <= 100) {
        double timeForcaBruta = runExperiments(solveForcaBruta, w, valor, peso, ansForcaBruta, 10);
        cout << "Forca Bruta        | Resultado: " << ansForcaBruta << "\t| Tempo Medio: " << timeForcaBruta << " s\n";
    } else {
        cout << "Forca Bruta        | Ignorado (n = " << n << " eh muito grande para O(2^n))\n";
    }
    
    cout << "============================================================\n\n";
}

int main() {
    gerarTestes();

    vector<string> arquivos = {
        "Instancias/instancia_1_n20_Q10.txt",
        "Instancias/instancia_2_n50_Q30.txt",
        "Instancias/instancia_3_n100_Q30.txt",
        "Instancias/instancia_4_n200_Q50.txt",
        "Instancias/instancia_5_n500_Q10.txt",
        "Instancias/instancia_6_n500_Q100.txt",
        "Instancias/instancia_7_n1000_Q50.txt",
        "Instancias/instancia_8_n10000_Q100.txt",
        "Instancias/instancia_9_n500000_Q100.txt"
    };

    cout << "--- Iniciando Testes de Desempenho (Media de 10 execucoes) ---\n\n";

    for (const string& arquivo : arquivos) {
        testarInstancia(arquivo);
    }

    cout << "Todos os testes foram concluidos com sucesso!\n";
}