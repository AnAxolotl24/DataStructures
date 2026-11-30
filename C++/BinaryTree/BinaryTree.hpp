#ifndef BINARY_TREE_HPP
#define BINARY_TREE_HPP

class TreeNode{
    private:
        int val;
        TreeNode* left;
        TreeNode* right;

    friend class BinaryTree;

    public:
        TreeNode(int value);
        ~TreeNode();

        bool operator==(const TreeNode& other) const;
        bool operator!=(const TreeNode& other) const;
};

class BinaryTree{
    private:
        TreeNode* root;
        int height;
        int size;

        void print_n_spaces(int n);
    public:
        BinaryTree();
        ~BinaryTree();
        bool operator==(const BinaryTree& other) const;
        bool operator!=(const BinaryTree& other) const;
        BinaryTree(const BinaryTree& other);

        void add_value(int value);
        void clear();
        bool is_empty() const;
        bool is_full();

        bool search(int value);
        void display();

        int get_height() const;
        int get_size() const;
        int get_root() const;
        int get_max() const;
        int get_min() const;
        int get_level(int value) const;

        int count_leaves() const;
        int count_internal_nodes() const;
        int count_nodes_at_level(int n);


        
};

#endif