#include <iostream>
using namespace std;

int n = 4, m = 3;
int a[10][10] = {
    {0,1,1,1},
    {1,0,1,0},
    {1,1,0,1},
    {1,0,1,0}
};
int color[10];

bool safe(int v, int c) {
    for (int i = 0; i < n; i++)
        if (a[v][i] && color[i] == c)
            return false;
    return true;
}

bool solve(int v) {
    if (v == n) return true;

    for (int c = 1; c <= m; c++) {
        if (safe(v,c)) {
            color[v] = c;
            if (solve(v+1)) return true;
            color[v] = 0;
        }
    }
    return false;
}

int main() {
    if (solve(0)) {
        for (int i = 0; i < n; i++)
            cout << "Vertex " << i << ": " << color[i] << endl;
    } else cout << "No solution";
}