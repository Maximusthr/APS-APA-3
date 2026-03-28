#include "../Headers/forca_bruta.hpp"
#include <algorithm>

int ForcaBruta(int idx, int W, vector<int> &valor, vector<int> &peso){
    if (idx == valor.size() || W == 0) return 0;
    
    if (peso[idx] > W) return ForcaBruta(idx+1, W, valor, peso);

    int ans = max(ForcaBruta(idx+1, W, valor, peso), ForcaBruta(idx+1, W-peso[idx], valor, peso) + valor[idx]);
    return ans;
}

int solveForcaBruta(int W, vector<int> &valor, vector<int> &peso){
    return(ForcaBruta(0, W, valor, peso));
}
