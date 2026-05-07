#include "bpt.h"
#include <algorithm>

BPTree::BPTree() : root(nullptr) {
    // Initialize with empty root
    root = std::make_shared<Node>();
}

BPTree::~BPTree() {
    // Smart pointers will handle cleanup
}

bool BPTree::search_in_leaf(std::shared_ptr<Node> leaf, const std::string& key, int value) {
    for (int i = 0; i < leaf->key_count; i++) {
        if (leaf->keys[i] == key && leaf->values[i] == value) {
            return true;
        }
    }
    return false;
}

void BPTree::insert(const std::string& key, int value) {
    // First check if the key-value pair already exists
    std::shared_ptr<Node> leaf = find_leaf(root, key);
    if (leaf && search_in_leaf(leaf, key, value)) {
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

    std::shared_ptr<Node> leaf = find_leaf(root, key);

    // Search in current leaf and following leaves (for duplicates)
    while (leaf) {
        for (int i = 0; i < leaf->key_count; i++) {
            if (leaf->keys[i] == key) {
                result.push_back(leaf->values[i]);
            } else if (leaf->keys[i] > key) {
                // No more matching keys
                std::sort(result.begin(), result.end());
                return result;
            }
        }
        leaf = leaf->next_leaf;
    }

    std::sort(result.begin(), result.end());
    return result;
}

std::shared_ptr<BPTree::Node> BPTree::find_leaf(std::shared_ptr<Node> node, const std::string& key) {
    if (!node) return nullptr;

    while (!node->is_leaf) {
        // Find child to follow
        int i = 0;
        while (i < node->key_count && key >= node->keys[i]) {
            i++;
        }
        node = node->children[i];
        if (!node) return nullptr;
    }

    return node;
}

void BPTree::remove_from_leaf(std::shared_ptr<Node> leaf, const std::string& key, int value) {
    int idx = -1;
    for (int i = 0; i < leaf->key_count; i++) {
        if (leaf->keys[i] == key && leaf->values[i] == value) {
            idx = i;
            break;
        }
    }

    if (idx == -1) return;  // Not found

    // Remove from leaf
    for (int i = idx; i < leaf->key_count - 1; i++) {
        leaf->keys[i] = leaf->keys[i + 1];
        leaf->values[i] = leaf->values[i + 1];
    }
    leaf->key_count--;
}

void BPTree::remove(const std::string& key, int value) {
    if (!root) return;

    // Find the leaf node containing the key-value pair
    std::shared_ptr<Node> leaf = find_leaf(root, key);
    if (!leaf) return;

    remove_from_leaf(leaf, key, value);

    // Note: In a complete B+ tree implementation, we would need to handle
    // underflow and rebalancing here. For now, we'll keep it simple.
}