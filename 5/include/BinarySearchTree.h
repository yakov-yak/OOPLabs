#pragma once

#include "Selection.h"

#include <cstddef>
#include <memory>

class ComplexNumber;
class Criterion;

class BinarySearchTree {
public:
    BinarySearchTree() noexcept;
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;
    BinarySearchTree(BinarySearchTree&& other) noexcept;
    BinarySearchTree& operator=(BinarySearchTree&& other) noexcept;
    ~BinarySearchTree();

    bool insert(const ComplexNumber& value);
    std::weak_ptr<ComplexNumber> find(const ComplexNumber& key) const;
    bool remove(const ComplexNumber& key);

    std::size_t size() const noexcept;
    std::size_t height() const noexcept;
    Selection select(const Criterion& criterion) const;

    void printInorder() const;
    void printReverseInorder() const;

private:
    struct Node;
    std::unique_ptr<Node> root_;
    std::size_t size_{0};

    static bool insertNode(std::unique_ptr<Node>& node,
                           const std::shared_ptr<ComplexNumber>& value);
    static std::weak_ptr<ComplexNumber> findNode(const Node* node,
                                                  const ComplexNumber& key);
    static bool removeNode(std::unique_ptr<Node>& node, const ComplexNumber& key);
    static std::shared_ptr<ComplexNumber> extractMin(std::unique_ptr<Node>& node);
    static std::size_t heightNode(const Node* node) noexcept;
    static void selectNode(const Node* node, const Criterion& criterion,
                           Selection& result);
    static void printNode(const Node* node);
    static void printReverseNode(const Node* node);
};
