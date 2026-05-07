#include "bpt.h"
#include <algorithm>

BPTree::BPTree() : root(nullptr) {
    // Initialize with empty root
    root = std::make_shared<Node>();
}

BPTree::~BPTree() {
    // Smart pointers will handle cleanup
}

void BPTree::insert(const std::string& key, int value) {
    // Check if key-value pair already exists
    auto it = data.find(key);
    if (it != data.end() && it->second.count(value) > 0) {
        return;  // Duplicate, don't insert
    }

    // Insert into B+ tree
    if (!root) {
        root = std::make_shared<Node>();
    }

    std::string split_key;
    int split_value;
    std::shared_ptr<Node> split_node = nullptr;

    insert_recursive(root, key, value, split_key, split_value, split_node);

    // If root was split, create new root
    if (!split_key.empty()) {
        std::shared_ptr<Node> new_root = std::make_shared<Node>();
        new_root->is_leaf = false;
        new_root->keys[0] = split_key;
        new_root->children[0] = root;
        new_root->children[1] = split_node;
        new_root->key_count = 1;
        root = new_root;
    }

    // Also update the in-memory map
    data[key].insert(value);
}

void BPTree::insert_recursive(std::shared_ptr<Node> node, const std::string& key, int value,
                              std::string& split_key, int& split_value, std::shared_ptr<Node>& split_node) {
    if (node->is_leaf) {
        // Find insertion position
        int i = 0;
        while (i < node->key_count && (node->keys[i] < key || (node->keys[i] == key && node->values[i] < value))) {
            i++;
        }

        if (node->key_count < MAX_KEYS) {
            // Simple insertion
            for (int j = node->key_count; j > i; j--) {
                node->keys[j] = node->keys[j-1];
                node->values[j] = node->values[j-1];
            }
            node->keys[i] = key;
            node->values[i] = value;
            node->key_count++;
            split_key = "";
        } else {
            // Split the node
            split_node_impl(node, key, value, "", 0, split_key, split_value, split_node);
        }
    } else {
        // Find child to follow
        int i = 0;
        while (i < node->key_count && key > node->keys[i]) {
            i++;
        }

        std::shared_ptr<Node> child = node->children[i];
        insert_recursive(child, key, value, split_key, split_value, split_node);

        if (!split_key.empty()) {
            // Insert separator in this node
            if (node->key_count < MAX_KEYS) {
                // Simple insertion
                for (int j = node->key_count; j > i; j--) {
                    node->keys[j] = node->keys[j-1];
                    node->children[j+1] = node->children[j];
                }
                node->keys[i] = split_key;
                node->children[i+1] = split_node;
                node->key_count++;
                split_key = "";
            } else {
                // Split this node too
                std::shared_ptr<Node> new_split_node = nullptr;
                std::string new_split_key;
                int new_split_value;
                split_node_impl(node, split_key, 0, split_key, 0,
                               new_split_key, new_split_value, new_split_node);
                split_key = new_split_key;
                split_value = new_split_value;
                split_node = new_split_node;
            }
        }
    }
}

void BPTree::split_node_impl(std::shared_ptr<Node> node, const std::string& key, int value,
                             const std::string& new_key, int new_value,
                             std::string& split_key, int& split_value, std::shared_ptr<Node>& split_node) {
    std::shared_ptr<Node> new_node = std::make_shared<Node>();
    new_node->is_leaf = node->is_leaf;

    // Temporary arrays for splitting
    std::string temp_keys[MAX_KEYS + 1];
    int temp_values[MAX_KEYS + 1];

    // Copy current keys and values
    for (int i = 0; i < node->key_count; i++) {
        temp_keys[i] = node->keys[i];
        temp_values[i] = node->values[i];
    }

    // Find position for new key
    int insert_pos = 0;
    while (insert_pos < node->key_count && (temp_keys[insert_pos] < key ||
           (temp_keys[insert_pos] == key && temp_values[insert_pos] < value))) {
        insert_pos++;
    }

    // Insert new key-value pair
    for (int i = node->key_count; i > insert_pos; i--) {
        temp_keys[i] = temp_keys[i-1];
        temp_values[i] = temp_values[i-1];
    }
    temp_keys[insert_pos] = key;
    temp_values[insert_pos] = value;

    // Split point
    int split_point = (MAX_KEYS + 1) / 2;

    // Copy to new node
    int j = 0;
    for (int i = split_point; i <= MAX_KEYS; i++) {
        new_node->keys[j] = temp_keys[i];
        new_node->values[j] = temp_values[i];
        j++;
    }

    node->key_count = split_point;
    new_node->key_count = j;

    split_key = new_node->keys[0];
    split_node = new_node;
}

std::vector<int> BPTree::find(const std::string& key) {
    std::vector<int> result;

    auto it = data.find(key);
    if (it != data.end()) {
        result.assign(it->second.begin(), it->second.end());
        std::sort(result.begin(), result.end());
    }

    return result;
}

void BPTree::remove(const std::string& key, int value) {
    auto it = data.find(key);
    if (it != data.end()) {
        it->second.erase(value);
        if (it->second.empty()) {
            data.erase(it);
        }
    }
}