#ifndef DEPARTMENTTREE_H
#define DEPARTMENTTREE_H

#include <string>
#include <vector>

// Represents a single department in the general tree hierarchy
struct DepartmentNode {
    std::string name;
    DepartmentNode* parent;
    std::vector<DepartmentNode*> children;

    DepartmentNode(const std::string& deptName, DepartmentNode* parentPtr = nullptr)
        : name(deptName), parent(parentPtr) {}
};

// General tree storing academic departments and supporting searches, traversals, and statistics
class DepartmentTree {
private:
    DepartmentNode* root;

    // Repeatedly frees all dynamically allocated nodes
    void clearHelper(DepartmentNode* node);

    // Case-insensitive, trimmed comparison helper
    static std::string normalizeKey(const std::string& text);

    // Searches for a node by department name 
    DepartmentNode* searchHelper(DepartmentNode* node, const std::string& targetKey) const;

    // Computes depth (edges from root; root is depth 0)
    int getDepth(const DepartmentNode* target) const;

    // Hierarchy and traversal helpers
    void displayHierarchyHelper(const DepartmentNode* node, int depth) const;
    void preorderHelper(const DepartmentNode* node, std::vector<std::string>& result) const;
    void postorderHelper(const DepartmentNode* node, std::vector<std::string>& result) const;

    // Statistics helpers
    void countNodesAndLeaves(const DepartmentNode* node, int& totalCount, int& leafCount) const;
    int calculateHeight(const DepartmentNode* node) const;

public:
    DepartmentTree();
    ~DepartmentTree();

    bool isEmpty() const;

    // Loads a record from departments.txt according to Section 5.5 rules.
    // Returns true if accepted; sets errorReason if rejected.
    bool loadRecord(const std::string& deptName, const std::string& parentName, std::string& errorReason);

    // Adds a department interactively from the menu (in-memory only).
    // If tree is empty, creates root directly (parentName is ignored).
    // Otherwise requires an existing parent and rejects duplicates or empty names.
    bool addFromMenu(const std::string& deptName, const std::string& parentName, std::string& errorReason);

    // Searches by department name ignoring case and outer whitespace, and prints details
    bool searchAndDisplay(const std::string& queryName) const;

    // Displays hierarchy in preorder with 4 spaces per depth level
    void displayHierarchy() const;

    // Traversals (sequence without indentation; siblings in insertion order)
    void displayPreorder() const;
    void displayPostorder() const;
    void displayLevelOrder() const;

    // Displays total departments, leaf count, and tree height
    void displayStatistics() const;
};

#endif
