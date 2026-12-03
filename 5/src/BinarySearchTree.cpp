#include "../include/BinarySearchTree.h"
#include "../include/ComplexNumber.h"
#include "../include/Criterion.h"

#include <iostream>
#include <utility>

struct BinarySearchTree::Node {
    explicit Node(std::shared_ptr<ComplexNumber> item)
        : data(std::move(item)) {}

    std::shared_ptr<ComplexNumber> data;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
};

BinarySearchTree::BinarySearchTree() noexcept = default;

BinarySearchTree::BinarySearchTree(BinarySearchTree&& other) noexcept
    : root_(std::move(other.root_)), size_(other.size_) {
    other.size_ = 0;
}

BinarySearchTree& BinarySearchTree::operator=(BinarySearchTree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = other.size_;
        other.size_ = 0;
    }
    return *this;
}

BinarySearchTree::~BinarySearchTree() = default;

bool BinarySearchTree::insert(const ComplexNumber& value) {
    auto stored = std::make_shared<ComplexNumber>(value);
    if (!insertNode(root_, stored)) return false;
    ++size_;
    return true;
}

bool BinarySearchTree::insertNode(std::unique_ptr<Node>& node,
                                  const std::shared_ptr<ComplexNumber>& value) {
    if (!node) {
        node = std::make_unique<Node>(value);
        return true;
    }
    if (*value == *node->data) return false;
    if (*value < *node->data) return insertNode(node->left, value);
    return insertNode(node->right, value);
}

std::weak_ptr<ComplexNumber> BinarySearchTree::find(const ComplexNumber& key) const {
    return findNode(root_.get(), key);
}

std::weak_ptr<ComplexNumber> BinarySearchTree::findNode(const Node* node,
                                                         const ComplexNumber& key) {
    if (!node) return {};
    if (key == *node->data) return node->data;
    if (key < *node->data) return findNode(node->left.get(), key);
    return findNode(node->right.get(), key);
}

bool BinarySearchTree::remove(const ComplexNumber& key) {
    if (!removeNode(root_, key)) return false;
    --size_;
    return true;
}

bool BinarySearchTree::removeNode(std::unique_ptr<Node>& node,
                                  const ComplexNumber& key) {
    if (!node) return false;

    if (key < *node->data) return removeNode(node->left, key);
    if (*node->data < key) return removeNode(node->right, key);

    // Found target: leaf or one child.
    if (!node->left) {
        node = std::move(node->right);
        return true;
    }
    if (!node->right) {
        node = std::move(node->left);
        return true;
    }

    // Two children: replace payload with inorder successor's payload.
    node->data = extractMin(node->right);
    return true;
}

std::shared_ptr<ComplexNumber> BinarySearchTree::extractMin(std::unique_ptr<Node>& node) {
    if (!node->left) {
        auto result = node->data;
        node = std::move(node->right);
        return result;
    }
    return extractMin(node->left);
}

std::size_t BinarySearchTree::size() const noexcept { return size_; }

std::size_t BinarySearchTree::height() const noexcept {
    return heightNode(root_.get());
}

std::size_t BinarySearchTree::heightNode(const Node* node) noexcept {
    if (!node) return 0;
    const auto left_height = heightNode(node->left.get());
    const auto right_height = heightNode(node->right.get());
    return 1 + (left_height > right_height ? left_height : right_height);
}

Selection BinarySearchTree::select(const Criterion& criterion) const {
    Selection result;
    selectNode(root_.get(), criterion, result);
    return result;
}

void BinarySearchTree::selectNode(const Node* node, const Criterion& criterion,
                                  Selection& result) {
    if (!node) return;
    selectNode(node->left.get(), criterion, result);
    if (criterion.matches(*node->data)) result.push(node->data);
    selectNode(node->right.get(), criterion, result);
}

void BinarySearchTree::printInorder() const {
    printNode(root_.get());
}

void BinarySearchTree::printNode(const Node* node) {
    if (!node) return;
    printNode(node->left.get());
    std::cout << *node->data << " | modulus = " << node->data->modulus() << '\n';
    printNode(node->right.get());
}

void BinarySearchTree::printReverseInorder() const {
    printReverseNode(root_.get());
}

void BinarySearchTree::printReverseNode(const Node* node) {
    if (!node) return;
    printReverseNode(node->right.get());
    std::cout << *node->data << " | modulus = " << node->data->modulus() << '\n';
    printReverseNode(node->left.get());
}
