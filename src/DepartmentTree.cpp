#include "DepartmentTree.h"
#include <cctype>
#include <iostream>
#include <queue>

// Initializes an empty department tree with a null root pointer.
DepartmentTree::DepartmentTree() : root(nullptr) {}

// Releases all dynamically allocated nodes in the tree upon destruction.
DepartmentTree::~DepartmentTree() {
    clearHelper(root);
    root = nullptr;
}

// Repeatedly deletes a subtree in postorder so children are freed before their parent.
void DepartmentTree::clearHelper(DepartmentNode* node) {
    if (node == nullptr) {
        return;
    }
    for (DepartmentNode* child : node->children) {
        clearHelper(child);
    }
    delete node;
}

// Returns true if the department tree currently has no root node.
bool DepartmentTree::isEmpty() const {
    return root == nullptr;
}

// Trims leading/trailing whitespace and converts ASCII text to lowercase.
std::string DepartmentTree::normalizeKey(const std::string& text) {
    size_t start = 0;
    while (start < text.size() &&
           (text[start] == ' ' || text[start] == '\t' || text[start] == '\r' || text[start] == '\n')) {
        ++start;
    }

    size_t end = text.size();
    while (end > start &&
           (text[end - 1] == ' ' || text[end - 1] == '\t' || text[end - 1] == '\r' || text[end - 1] == '\n')) {
        --end;
    }

    std::string trimmed = text.substr(start, end - start);
    std::string lower;
    lower.reserve(trimmed.size());
    for (unsigned char ch : trimmed) {
        lower.push_back(static_cast<char>(std::tolower(ch)));
    }
    return lower;
}

// Repeatedly searches the subtree for a node matching targetKey.
DepartmentNode* DepartmentTree::searchHelper(DepartmentNode* node, const std::string& targetKey) const {
    if (node == nullptr) {
        return nullptr;
    }
    if (normalizeKey(node->name) == targetKey) {
        return node;
    }
    for (DepartmentNode* child : node->children) {
        DepartmentNode* found = searchHelper(child, targetKey);
        if (found != nullptr) {
            return found;
        }
    }
    return nullptr;
}

// Computes the depth of target.
int DepartmentTree::getDepth(const DepartmentNode* target) const {
    int depth = 0;
    const DepartmentNode* curr = target;
    while (curr != nullptr && curr->parent != nullptr) {
        ++depth;
        curr = curr->parent;
    }
    return depth;
}

// Validates and inserts a department record from departments.txt; sets errorReason if rejected.
bool DepartmentTree::loadRecord(const std::string& deptName, const std::string& parentName, std::string& errorReason) {
    std::string deptKey = normalizeKey(deptName);
    if (deptKey.empty()) {
        errorReason = "empty department name";
        return false;
    }

    // Reject duplicate department names ignoring case and outer whitespace.
    if (searchHelper(root, deptKey) != nullptr) {
        errorReason = "duplicate department name '" + deptName + "'";
        return false;
    }

    // First valid record becomes the root and must specify NONE as its parent.
    if (root == nullptr) {
        if (parentName != "NONE") {
            errorReason = "first valid department must have parent NONE (got '" + parentName + "')";
            return false;
        }
        root = new DepartmentNode(deptName, nullptr);
        return true;
    }

    // Subsequent departments must reference an already accepted parent department.
    std::string parentKey = normalizeKey(parentName);
    if (parentKey.empty() || parentKey == "none") {
        errorReason = "invalid parent '" + parentName + "'";
        return false;
    }

    DepartmentNode* parentNode = searchHelper(root, parentKey);
    if (parentNode == nullptr) {
        errorReason = "unknown parent department '" + parentName + "'";
        return false;
    }

    DepartmentNode* childNode = new DepartmentNode(deptName, parentNode);
    parentNode->children.push_back(childNode);
    return true;
}

// Adds a department in memory from the menu; creates root directly if empty or requires an existing parent.
bool DepartmentTree::addFromMenu(const std::string& deptName, const std::string& parentName, std::string& errorReason) {
    std::string deptKey = normalizeKey(deptName);
    if (deptKey.empty()) {
        errorReason = "department name cannot be blank";
        return false;
    }

    // Reject duplicate department names ignoring case and outer whitespace.
    if (searchHelper(root, deptKey) != nullptr) {
        errorReason = "duplicate department name '" + deptName + "'";
        return false;
    }

    // If the tree is empty, create the root without needing a parent.
    if (root == nullptr) {
        root = new DepartmentNode(deptName, nullptr);
        return true;
    }

    std::string parentKey = normalizeKey(parentName);
    if (parentKey.empty()) {
        errorReason = "parent department name cannot be blank";
        return false;
    }

    DepartmentNode* parentNode = searchHelper(root, parentKey);
    if (parentNode == nullptr) {
        errorReason = "unknown parent department '" + parentName + "'";
        return false;
    }

    DepartmentNode* childNode = new DepartmentNode(deptName, parentNode);
    parentNode->children.push_back(childNode);
    return true;
}

// Searches for queryName ignoring case/outer whitespace and prints name, parent, child count, and depth.
bool DepartmentTree::searchAndDisplay(const std::string& queryName) const {
    std::string key = normalizeKey(queryName);
    if (key.empty()) {
        std::cout << "Error: Department name cannot be blank.\n";
        return false;
    }

    DepartmentNode* found = searchHelper(root, key);
    if (found == nullptr) {
        std::cout << "Department not found: " << queryName << "\n";
        return false;
    }

    std::string parentLabel = (found->parent == nullptr) ? "None" : found->parent->name;
    int childCount = static_cast<int>(found->children.size());
    int depth = getDepth(found);

    std::cout << "Department: " << found->name << "\n";
    std::cout << "Parent: " << parentLabel << "\n";
    std::cout << "Direct children: " << childCount << "\n";
    std::cout << "Depth: " << depth << "\n";
    return true;
}

// Repeatedly prints each node indented by four spaces per depth level in preorder.
void DepartmentTree::displayHierarchyHelper(const DepartmentNode* node, int depth) const {
    if (node == nullptr) {
        return;
    }
    for (int i = 0; i < depth; ++i) {
        std::cout << "    ";
    }
    std::cout << node->name << "\n";

    for (const DepartmentNode* child : node->children) {
        displayHierarchyHelper(child, depth + 1);
    }
}

// Displays the full department hierarchy with indentation, or a clear message if empty.
void DepartmentTree::displayHierarchy() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        return;
    }
    displayHierarchyHelper(root, 0);
}

// Collects department names in preorder (node first, then children in insertion order).
void DepartmentTree::preorderHelper(const DepartmentNode* node, std::vector<std::string>& result) const {
    if (node == nullptr) {
        return;
    }
    result.push_back(node->name);
    for (const DepartmentNode* child : node->children) {
        preorderHelper(child, result);
    }
}

// Prints the preorder traversal sequence without indentation.
void DepartmentTree::displayPreorder() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        return;
    }
    std::vector<std::string> result;
    preorderHelper(root, result);
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << result[i];
        if (i + 1 < result.size()) {
            std::cout << " -> ";
        }
    }
    std::cout << "\n";
}

// Collects department names in postorder (children in insertion order first, then node).
void DepartmentTree::postorderHelper(const DepartmentNode* node, std::vector<std::string>& result) const {
    if (node == nullptr) {
        return;
    }
    for (const DepartmentNode* child : node->children) {
        postorderHelper(child, result);
    }
    result.push_back(node->name);
}

// Prints the postorder traversal sequence without indentation.
void DepartmentTree::displayPostorder() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        return;
    }
    std::vector<std::string> result;
    postorderHelper(root, result);
    for (size_t i = 0; i < result.size(); ++i) {
        std::cout << result[i];
        if (i + 1 < result.size()) {
            std::cout << " -> ";
        }
    }
    std::cout << "\n";
}

// Traverses and prints departments level by level using a queue, visiting siblings in insertion order.
void DepartmentTree::displayLevelOrder() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        return;
    }

    std::queue<const DepartmentNode*> q;
    q.push(root);

    bool first = true;
    while (!q.empty()) {
        const DepartmentNode* curr = q.front();
        q.pop();

        if (!first) {
            std::cout << " -> ";
        }
        std::cout << curr->name;
        first = false;

        for (const DepartmentNode* child : curr->children) {
            q.push(child);
        }
    }
    std::cout << "\n";
}

// Counts total nodes and leaf nodes (nodes with zero children) across the subtree.
void DepartmentTree::countNodesAndLeaves(const DepartmentNode* node, int& totalCount, int& leafCount) const {
    if (node == nullptr) {
        return;
    }
    ++totalCount;
    if (node->children.empty()) {
        ++leafCount;
    }
    for (const DepartmentNode* child : node->children) {
        countNodesAndLeaves(child, totalCount, leafCount);
    }
}

// Calculates tree height in edges from root to deepest leaf (0 for a single-node root tree).
int DepartmentTree::calculateHeight(const DepartmentNode* node) const {
    if (node == nullptr || node->children.empty()) {
        return 0;
    }
    int maxChildHeight = 0;
    for (const DepartmentNode* child : node->children) {
        int h = calculateHeight(child);
        if (h > maxChildHeight) {
            maxChildHeight = h;
        }
    }
    return 1 + maxChildHeight;
}

// Displays total departments, leaf count, and tree height (or 0, 0, N/A if the tree is empty).
void DepartmentTree::displayStatistics() const {
    if (isEmpty()) {
        std::cout << "No departments are loaded.\n";
        std::cout << "Total departments: 0\n";
        std::cout << "Leaf departments: 0\n";
        std::cout << "Tree height: N/A\n";
        return;
    }

    int total = 0;
    int leaves = 0;
    countNodesAndLeaves(root, total, leaves);
    int height = calculateHeight(root);

    std::cout << "Total departments: " << total << "\n";
    std::cout << "Leaf departments: " << leaves << "\n";
    std::cout << "Tree height: " << height << "\n";
}
