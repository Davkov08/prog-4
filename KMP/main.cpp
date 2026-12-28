#include <bits/stdc++.h>
using namespace std;

string text, pattern;
int lps[100005];

void build_lps() {
    int len = 0;
    lps[0] = 0;
    for (int i = 1; i < pattern.size(); i++) {
        while (len > 0 && pattern[i] != pattern[len]) len = lps[len - 1];
        if (pattern[i] == pattern[len]) len++;
        lps[i] = len;
    }
}

void kmp() {
    int j = 0;
    for (int i = 0; i < text.size(); i++) {
        while (j > 0 && text[i] != pattern[j]) j = lps[j - 1];
        if (text[i] == pattern[j]) j++;
        if (j == pattern.size()) {
            cout << i - j + 1 << " ";
            j = lps[j - 1];
        }
    }
}

int main() {
    cin >> text >> pattern;
    build_lps();
    kmp();
}
