#ifndef BPT_H
#define BPT_H

#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <iostream>
#include <memory>

const int MAX_KEYS = 100;  // Maximum keys per node

class BPTree {
private:
    struct Node {
        bool is_leaf;
        int key_count;
        std::string keys[MAX_KEYS];
        int values[MAX_KEYS];  // For leaf nodes
        std::shared_ptr<Node> children[MAX_KEYS + 1];  // For internal nodes
        std::weak_ptr<Node> parent;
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
    std::map<std::string, std::set<int>> data;  // In-memory storage for simplicity

    void insert_recursive(std::shared_ptr<Node> node, const std::string& key, int value,
                          std::string& split_key, int& split_value, std::shared_ptr<Node>& split_node);
    void split_node_impl(std::shared_ptr<Node> node, const std::string& key, int value,
                         const std::string& new_key, int new_value,
                         std::string& split_key, int& split_value, std::shared_ptr<Node>& split_node);
    std::shared_ptr<Node> find_leaf(std::shared_ptr<Node> node, const std::string& key);

public:
    BPTree();
    ~BPTree();

    void insert(const std::string& key, int value);
    void remove(const std::string& key, int value);
    std::vector<int> find(const std::string& key);
};

#endif