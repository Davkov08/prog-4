#include <bits/stdc++.h>
using namespace std;

const long long B = 31, M = 1000000007;

// returns the first index where pattern is found, or -1
int rabin_karp(string s, string pattern) {
    int n = s.size(), m = pattern.size();
    if (m > n) return -1;

    long long power = 1; // B^(m-1)
    for (int i = 0; i < m - 1; i++) power = power * B % M;

    long long hs = 0, hp = 0;
    for (int i = 0; i < m; i++) {
        hs = (hs * B + s[i]) % M;
        hp = (hp * B + pattern[i]) % M;
    }

    for (int i = 0; i + m <= n; i++) {
        // same hash can be a collision, so check the letters too
        if (hs == hp && s.substr(i, m) == pattern) return i;
        if (i + m < n) {
            hs = (hs - s[i] * power % M + M) % M;
            hs = (hs * B + s[i + m]) % M;
        }
    }
    return -1;
}

int main() {
    string s, pattern;
    cin >> s >> pattern;
    cout << rabin_karp(s, pattern);
}
