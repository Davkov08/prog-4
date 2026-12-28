#include <bits/stdc++.h>
using namespace std;

bool is_prime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

// almost prime = has exactly two different prime divisors
bool almost_prime(int n) {
    int cnt = 0;
    for (int i = 2; i <= n; i++) {
        if (n % i == 0 && is_prime(i)) cnt++;
    }
    return cnt == 2;
}

int main() {
    int n;
    cin >> n;
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
        if (almost_prime(i)) cnt++;
    }
    cout << cnt;
}
