#include "../Headers/guloso.hpp"
#include <algorithm>

int solveGuloso(int W, vector<int> &valor, vector<int> &peso){
    int n = valor.size();
    vector<pair<double, int>> criterio(n);

    for (int i = 0; i < n; i++){
        criterio[i] = {(double)valor[i]/peso[i], i};
    }
    
    sort(criterio.begin(), criterio.end(), greater<pair<double, int>>());

    int ans = 0;
    int w_atual = W;
    
    for (int i = 0; i < n && w_atual > 0; i++) {
        int idx = criterio[i].second;
        if (peso[idx] <= w_atual) {
            w_atual -= peso[idx];
            ans += valor[idx];
        }
    }
    
    return ans;
}
