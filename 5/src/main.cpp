#include "../include/AllCriterion.h"
#include "../include/BinarySearchTree.h"
#include "../include/ComplexNumber.h"
#include "../include/ModulusIntervalCriterion.h"

#include <iostream>

int main() {
    BinarySearchTree tree;

    const ComplexNumber values[] = {
        {3.0, 4.0},   // modulus 5
        {1.0, 1.0},   // sqrt(2)
        {6.0, 8.0},   // modulus 10
        {0.0, 3.0},   // modulus 3
        {5.0, 12.0},  // modulus 13
        {8.0, 6.0}    // modulus 10: duplicate key, rejected
    };

    for (const auto& value : values) {
        std::cout << "Insert " << value << ": "
                  << (tree.insert(value) ? "ok" : "duplicate modulus") << '\n';
    }

    std::cout << "\nInorder traversal (ascending modulus):\n";
    tree.printInorder();

    ModulusIntervalCriterion interval(3.0, 11.0);
    Selection selected = tree.select(interval);

    std::cout << "\nSelection [3, 11): " << selected.size() << " records\n";
    for (std::size_t i = 0; i < selected.size(); ++i) {
        if (auto record = selected[i].lock()) {
            std::cout << *record << " | modulus = " << record->modulus() << '\n';
        } else {
            std::cout << "<expired>\n";
        }
    }

    AllCriterion all;
    std::cout << "\nAll records selected: " << tree.select(all).size() << '\n';

    ComplexNumber key(3.0, 4.0);
    tree.remove(key);
    std::cout << "\nSelection after removing modulus 5: " << selected.size() << " links\n";
    for (std::size_t i = 0; i < selected.size(); ++i) {
        if (auto record = selected[i].lock()) {
            std::cout << *record << " | modulus = " << record->modulus() << '\n';
        } else {
            std::cout << "<expired>\n";
        }
    }

    return 0;
}
