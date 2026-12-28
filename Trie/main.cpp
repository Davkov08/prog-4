#include <bits/stdc++.h>
using namespace std;

struct Node {
    string part;
    bool end = false;
    vector<Node*> children;
};

// how many characters are the same at the beginning
int common(string a, string b) {
    int i = 0;
    while (i < a.size() && i < b.size() && a[i] == b[i]) i++;
    return i;
}

void insert(Node* node, string word) {
    for (Node* child : node->children) {
        int k = common(child->part, word);
        if (k == 0) continue;

        // only a part of the edge matches, so split it in two
        if (k < child->part.size()) {
            Node* rest = new Node();
            rest->part = child->part.substr(k);
            rest->end = child->end;
            rest->children = child->children;

            child->part = child->part.substr(0, k);
            child->end = false;
            child->children = {rest};
        }

        if (k == word.size()) child->end = true;
        else insert(child, word.substr(k));
        return;
    }

    Node* leaf = new Node();
    leaf->part = word;
    leaf->end = true;
    node->children.push_back(leaf);
}

void print(Node* node, string word) {
    if (node->end) cout << word << "\n";
    for (Node* child : node->children) print(child, word + child->part);
}

void search(Node* node, string prefix, string word) {
    for (Node* child : node->children) {
        int k = common(child->part, prefix);
        if (k == 0) continue;
        if (k == prefix.size()) print(child, word + child->part);
        else if (k == child->part.size()) search(child, prefix.substr(k), word + child->part);
        return;
    }
}

int main() {
    ifstream file("../Trie/dictionary.txt");
    if (!file) {
        cout << "Cannot open dictionary.txt\n";
        return 0;
    }

    Node* root = new Node();
    string word;
    while (file >> word) insert(root, word);

    string prefix;
    cout << "Prefix: ";
    while (cin >> prefix && prefix != "exit") {
        search(root, prefix, "");
        cout << "Prefix: ";
    }
}
