#include <iostream>
using namespace std;

int n = 5;
int a[10][10] = {
    {0,1,0,1,0},
    {1,0,1,1,1},
    {0,1,0,0,1},
    {1,1,0,0,1},
    {0,1,1,1,0}
};
int path[10];

bool safe(int v, int pos) {
    if (!a[path[pos-1]][v]) return false;

    for (int i = 0; i < pos; i++)
        if (path[i] == v) return false;

    return true;
}

bool solve(int pos) {
    if (pos == n)
        return a[path[n-1]][path[0]];

    for (int v = 1; v < n; v++) {
        if (safe(v,pos)) {
            path[pos] = v;
            if (solve(pos+1)) return true;
            path[pos] = -1;
        }
    }
    return false;
}

int main() {
    for (int i = 0; i < n; i++) path[i] = -1;

    path[0] = 0;

    if (solve(1)) {
        for (int i = 0; i < n; i++)
            cout << path[i] << " -> ";
        cout << path[0];
    } else cout << "No Hamiltonian Cycle";
}