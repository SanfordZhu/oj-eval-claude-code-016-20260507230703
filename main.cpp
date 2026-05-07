#include "bpt.h"
#include <iostream>
#include <sstream>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    BPTree tree;
    int n;
    std::cin >> n;
    std::cin.ignore();

    for (int i = 0; i < n; i++) {
        std::string line;
        std::getline(std::cin, line);
        std::istringstream iss(line);

        std::string cmd;
        iss >> cmd;

        if (cmd == "insert") {
            std::string index;
            int value;
            iss >> index >> value;
            tree.insert(index, value);
        } else if (cmd == "delete") {
            std::string index;
            int value;
            iss >> index >> value;
            tree.remove(index, value);
        } else if (cmd == "find") {
            std::string index;
            iss >> index;
            std::vector<int> values = tree.find(index);

            if (values.empty()) {
                std::cout << "null\n";
            } else {
                std::sort(values.begin(), values.end());
                for (size_t j = 0; j < values.size(); j++) {
                    if (j > 0) std::cout << " ";
                    std::cout << values[j];
                }
                std::cout << "\n";
            }
        }
    }

    return 0;
}