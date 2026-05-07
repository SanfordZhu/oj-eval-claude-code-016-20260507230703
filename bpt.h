#ifndef BPT_H
#define BPT_H

#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <iostream>
#include <memory>
#include <algorithm>

const int MAX_KEYS = 100;  // Maximum keys per node

class BPTree {
private:
    struct Node {
        bool is_leaf;
        int key_count;
        std::string keys[MAX_KEYS];
        int values[MAX_KEYS];  // For leaf nodes
        std::shared_ptr<Node> children[MAX_KEYS + 1];  // For internal nodes
        std::shared_ptr<Node> next_leaf;  // For leaf nodes (linked list)

        Node() : is_leaf(true), key_count(0) {
            for (int i = 0; i < MAX_KEYS + 1; i++) {
                if (i < MAX_KEYS) {
                    values[i] = 0;
                }
            }
        }
    };

    std::shared_ptr<Node> root;

    void insert_in_leaf(std::shared_ptr<Node> leaf, const std::string& key, int value);
    void insert_in_parent(std::shared_ptr<Node> left, const std::string& key, std::shared_ptr<Node> right);
    std::shared_ptr<Node> find_leaf_for_key(const std::string& key);
    bool leaf_contains(std::shared_ptr<Node> leaf, const std::string& key, int value);
    void remove_from_leaf(std::shared_ptr<Node> leaf, const std::string& key, int value);

public:
    BPTree();
    ~BPTree();

    void insert(const std::string& key, int value);
    void remove(const std::string& key, int value);
    std::vector<int> find(const std::string& key);
};

#endif