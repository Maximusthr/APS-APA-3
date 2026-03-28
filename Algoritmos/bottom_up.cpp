#include "../Headers/bottom_up.hpp"
#include <algorithm>

int solveBottomUp(int W, vector<int> &valor, vector<int> &peso){
    int n = valor.size();
    
    vector<int> dp(W+1, 0);
    
    for (int i = 0; i < n; i++){
        for (int j = W; j >= peso[i]; j--){
            dp[j] = max(dp[j], dp[j - peso[i]] + valor[i]);
        }
    }

    return dp[W];
}
