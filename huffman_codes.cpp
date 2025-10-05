// huffman_codes.cpp
// Simple Huffman coding program in C++ (Preorder Traversal)

#include <iostream>
#include <queue>
#include <vector>
#include <string>
using namespace std;

// Node structure
struct Node {
    char ch;
    int freq;
    Node *left, *right;
    Node(char c, int f) {
        ch = c;
        freq = f;
        left = right = nullptr;
    }
};

// Compare function for min heap
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

// Preorder traversal to print codes
void printPreorder(Node* root, string code) {
    if (!root) return;

    if (!root->left && !root->right) {
        cout << code << "   ";
        return;
    }

    printPreorder(root->left, code + "0");
    printPreorder(root->right, code + "1");
}

int main() {
    string S = "abcdef";
    int freq[] = {5, 9, 12, 13, 16, 45};
    int n = S.size();

    priority_queue<Node*, vector<Node*>, Compare> pq;

    for (int i = 0; i < n; i++) {
        pq.push(new Node(S[i], freq[i]));
    }

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* parent = new Node('#', left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        pq.push(parent);
    }

    Node* root = pq.top();
    printPreorder(root, "");
    cout << endl;

    return 0;
}

