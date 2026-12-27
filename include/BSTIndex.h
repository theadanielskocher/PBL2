#ifndef BSTINDEX_H
#define BSTINDEX_H

#include <string>
#include <iostream>

using namespace std;

template <typename T>
class BSTNode {
public:
    string key;
    T dataRef;
    BSTNode* left;
    BSTNode* right;

    BSTNode(string k, T ref) : key(k), dataRef(ref), left(nullptr), right(nullptr) {}
};

template <typename T>
class BSTIndex {
private:
    BSTNode<T>* root;

    void insertInternal(BSTNode<T>*& node, const string& key, T dataRef) {
        if (node == nullptr) {
            node = new BSTNode<T>(key, dataRef);
            return;
        }
        if (key < node->key) {
            insertInternal(node->left, key, dataRef);
        } else if (key > node->key) {
            insertInternal(node->right, key, dataRef);
        } else {
            node->dataRef = dataRef;
        }
    }

    T searchInternal(BSTNode<T>* node, const string& key) const {
        if (node == nullptr) return nullptr;
        if (key == node->key) return node->dataRef;
        if (key < node->key) return searchInternal(node->left, key);
        return searchInternal(node->right, key);
    }

    BSTNode<T>* findMin(BSTNode<T>* node) {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    BSTNode<T>* removeInternal(BSTNode<T>* node, const string& key) {
        if (node == nullptr) return nullptr;

        if (key < node->key) {
            node->left = removeInternal(node->left, key);
        } else if (key > node->key) {
            node->right = removeInternal(node->right, key);
        } else {
            // Nút có 0 hoặc 1 con
            if (node->left == nullptr) {
                BSTNode<T>* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                BSTNode<T>* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode<T>* temp = findMin(node->right);
            node->key = temp->key;
            node->dataRef = temp->dataRef;
            node->right = removeInternal(node->right, temp->key);
        }
        return node;
    }

    void clearInternal(BSTNode<T>* node) {
        if (node != nullptr) {
            clearInternal(node->left);
            clearInternal(node->right);
            delete node;
        }
    }

public:
    BSTIndex() : root(nullptr) {}

    ~BSTIndex() {
        clear();
    }

    void clear() {
        clearInternal(root);
        root = nullptr;
    }

    void insert(const string& key, T dataRef) {
        insertInternal(root, key, dataRef);
    }

    T search(const string& key) const {
        return searchInternal(root, key);
    }

    void remove(const string& key) {
        root = removeInternal(root, key);
    }
};

#endif