#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

// (5c) Utilidad: verificar A[i] <= A[i+k]
static bool is_k_sorted(const vector<long long>& A, int k) {
    int n = (int)A.size();
    if (k <= 0) return false;
    for (int i = 0; i + k < n; ++i)
        if (A[i] > A[i + k]) return false;
    return true;
}

// (5d) k-sort en O(n log(n/k))
static void k_sort(vector<long long>& A, int k) {
    int n = (int)A.size();
    if (k <= 0) return;
    for (int r = 0; r < k; ++r) {
        vector<long long> tmp;
        for (int i = r; i < n; i += k) tmp.push_back(A[i]); // subsecuencia r mod k
        sort(tmp.begin(), tmp.end());
        int t = 0;
        for (int i = r; i < n; i += k) A[i] = tmp[t++];     // reescribir
    }
}

// (5e) ordenar un k-sorted en O(n log k)
static void sort_k_sorted(vector<long long>& A, int k) {
    int n = (int)A.size();
    if (n == 0) return;
    int win = min(n, k + 1);
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    int i = 0;
    for (; i < win; ++i) pq.push(A[i]);
    int w = 0;
    for (; i < n; ++i) { A[w++] = pq.top(); pq.pop(); pq.push(A[i]); }
    while (!pq.empty()) { A[w++] = pq.top(); pq.pop(); }
}

// (4) Algoritmo XX (versión iterativa)
static long long minXX(const vector<long long>& A) {
    if (A.empty()) throw runtime_error("Empty array");
    long long m = A[0];
    for (size_t i = 1; i < A.size(); ++i) m = min(m, A[i]);
    return m;
}

// Demo mínima 
int main() {
    vector<long long> arr = {10, 3, 7, 4, 12, 5, 9, 6};
    int k = 3;

    vector<long long> A = arr;
    k_sort(A, k);
    cout << "k-sorted (k=" << k << "): ";
    for (auto x : A) cout << x << ' ';
    cout << "\nA[i] <= A[i+k]?  " << (is_k_sorted(A, k) ? "OK" : "FAIL") << "\n";

    sort_k_sorted(A, k);
    cout << "Ordenado desde k-sorted: ";
    for (auto x : A) cout << x << ' ';
    cout << "\nMin via minXX (Prob.4): " << minXX(arr) << "\n";
    return 0;
}
