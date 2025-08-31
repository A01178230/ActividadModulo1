#pragma once
#include <algorithm>
#include <functional>
#include <limits>
#include <numeric>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Product {
    string id, name;
    int w, v;
};

// 1. Greedy por densidad
inline pair<int, vector<string>> solve_greedy(const vector<Product>& items, int W) {
    vector<int> idx(items.size());
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b){
        const auto &A = items[a], &B = items[b];
        double da = (A.w==0? numeric_limits<double>::infinity() : (double)A.v/A.w);
        double db = (B.w==0? numeric_limits<double>::infinity() : (double)B.v/B.w);
        if (da!=db) return da>db;
        if (A.w!=B.w) return A.w<B.w;
        return A.id<B.id;
    });
    int curW=0, curV=0; vector<string> choose;
    for (int j: idx)
        if (curW + items[j].w <= W) { curW += items[j].w; curV += items[j].v; choose.push_back(items[j].id); }
    return {curV, choose};
}

// 2. DP exacto O(nW) con reconstrucción
inline pair<int, vector<string>> solve_dp(const vector<Product>& items, int W) {
    int n = (int)items.size();
    vector<vector<int>> dp(n+1, vector<int>(W+1, 0));
    vector<vector<char>> take(n+1, vector<char>(W+1, 0));
    for (int i=1;i<=n;++i){
        int wi=items[i-1].w, vi=items[i-1].v;
        for(int w=0; w<=W; ++w){
            dp[i][w]=dp[i-1][w];
            if (wi<=w && dp[i-1][w-wi]+vi > dp[i][w]){
                dp[i][w]=dp[i-1][w-wi]+vi; take[i][w]=1;
            }
        }
    }
    // reconstrucción
    int w=W; vector<string> ids;
    for (int i=n;i>=1;--i) if (take[i][w]) { ids.push_back(items[i-1].id); w-=items[i-1].w; }
    reverse(ids.begin(), ids.end());
    return {dp[n][W], ids};
}

// 3. Backtracking con Branch&Bound
inline double fractional_bound(int i, int Wleft, const vector<Product>& ord) {
    double value=0;
    for (int k=i; k<(int)ord.size() && Wleft>0; ++k){
        if (ord[k].w <= Wleft) { value += ord[k].v; Wleft -= ord[k].w; }
        else { value += (double)ord[k].v * (double)Wleft / (double)ord[k].w; break; }
    }
    return value;
}

inline pair<int, vector<string>> solve_bb(const vector<Product>& items, int W) {
    vector<Product> ord = items;
    sort(ord.begin(), ord.end(), [](const Product& A, const Product& B){
        double da = (A.w==0? numeric_limits<double>::infinity() : (double)A.v/A.w);
        double db = (B.w==0? numeric_limits<double>::infinity() : (double)B.v/B.w);
        if (da!=db) return da>db;
        if (A.w!=B.w) return A.w<B.w;
        return A.id<B.id;
    });
    int n = (int)ord.size();
    vector<int> bestSel(n,0), curSel(n,0);
    int bestV=0, curW=0, curV=0;
    function<void(int)> dfs = [&](int i){
        if (i==n){ if (curV>bestV){bestV=curV; bestSel=curSel;} return; }
        double ub = (double)curV + fractional_bound(i, W-curW, ord);
        if (ub <= bestV + 1e-12) return;            // poda
        if (curW + ord[i].w <= W){                  // tomar i
            curW += ord[i].w; curV += ord[i].v; curSel[i]=1;
            dfs(i+1);
            curSel[i]=0; curW -= ord[i].w; curV -= ord[i].v;
        }
        dfs(i+1);                                   // no tomar i
    };
    dfs(0);
    vector<string> ids; for (int i=0;i<n;++i) if (bestSel[i]) ids.push_back(ord[i].id);
    return {bestV, ids};
}
