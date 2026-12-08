#include <iostream>
#include <vector>
using namespace std;

int n;

bool safe(vector<vector<int>>& a, int r, int c) {
    for (int i = 0; i < r; i++)
        if (a[i][c]) return false;

    for (int i=r-1,j=c-1; i>=0 && j>=0; i--,j--)
        if (a[i][j]) return false;

    for (int i=r-1,j=c+1; i>=0 && j<n; i--,j++)
        if (a[i][j]) return false;

    return true;
}

bool solve(vector<vector<int>>& a, int r) {
    if (r == n) return true;

    for (int c = 0; c < n; c++) {
        if (safe(a,r,c)) {
            a[r][c] = 1;
            if (solve(a,r+1)) return true;
            a[r][c] = 0;
        }
    }
    return false;
}

int main() {
    cin >> n;
    vector<vector<int>> a(n, vector<int>(n,0));

    if (solve(a,0)) {
        for (auto row : a) {
            for (int x : row) cout << x << " ";
            cout << endl;
        }
    } else cout << "No solution";
}