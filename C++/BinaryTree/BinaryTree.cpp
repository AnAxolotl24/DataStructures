#include <iostream>
#include <queue>
#include "BinaryTree.hpp"

TreeNode::TreeNode(int value){
    val = value;
    left = nullptr;
    right = nullptr;
}

TreeNode::~TreeNode(){
    delete left;
    delete right;
}

bool TreeNode::operator==(const TreeNode& other) const{
    return other.val == val;
 }

bool TreeNode::operator!=(const TreeNode& other) const{
    return !(other == *this);
}

void BinaryTree::print_n_spaces(int n){
    for(int i = 0; i < n; i++){
        std::cout << "  ";
    }
}

BinaryTree::BinaryTree(){
    root = nullptr;
    height = -1;
    size = 0;
}

BinaryTree::~BinaryTree(){
    delete root;
}

bool BinaryTree::operator==(const BinaryTree& other) const{
    if(size != other.size || height != other.height){
        return false;
    }
    std::queue<TreeNode*> qOther;
    std::queue<TreeNode*> qThis;
    qOther.push(other.root);
    qThis.push(root);
    TreeNode* currThis = nullptr;
    TreeNode* currOther = nullptr;
    while(!(qOther.empty() ||qThis.empty())){
        currThis = qThis.front();
        currOther = qOther.front();
        qThis.pop();
        qOther.pop();
        if(currThis == nullptr || currOther == nullptr){
            if(currThis == nullptr && currOther == nullptr){
                continue;
            }else{
                return false;
            }
        }
        if(currThis != currOther){
            return false;
        }
        qThis.push(currThis->left);
        qOther.push(currOther->left);
        qThis.push(currThis->right);
        qOther.push(currOther->right);
    }
    return true;
}

bool BinaryTree::operator!=(const BinaryTree& other) const{
    return !(*this == other);
}

BinaryTree::BinaryTree(const BinaryTree& other){
    size = 0;
    height = other.height;
    root = nullptr;
    std::queue<TreeNode*> queue;
    queue.push(other.root);
    TreeNode* curr = nullptr;
    while(!(queue.empty())){
        curr = queue.front();
        queue.pop();
        if(curr != nullptr){
            queue.push(curr->left);
            queue.push(curr->right);
            add_value(curr->val);
            
        }
    }
}

void BinaryTree::add_value(int value){
    TreeNode* curr = root;
    TreeNode* prec = nullptr;
    int curr_height = 0;
    size = size + 1;
    if(root == nullptr){
        root = new TreeNode(value);
        height = curr_height;
        return;
    }
    while(curr != nullptr){
        curr_height++;
        prec = curr;
        if(value < curr->val){
            curr = curr->right;
        }else{
            curr = curr->left;
        }
    }
    if(value < prec->val){
        prec->right = new TreeNode(value);
    }else{
        prec->left = new TreeNode(value);
    }
    height = curr_height;
}

void BinaryTree::clear(){
    delete root;
    root = nullptr;
    height = 0;
    size = 0;
}

bool BinaryTree::is_empty() const{
    return size == 0;
}

bool BinaryTree::is_full(){
    if(is_empty()){
        return true;
    }
    std::queue<TreeNode*> q;
    TreeNode* curr = nullptr;
    q.push(root);
    while(!q.empty()){
        curr = q.front();
        q.pop();
        if(curr != nullptr){
            q.push(curr->right);
            q.push(curr->left);
            if((curr->left == nullptr && curr->right != nullptr)){
                return false;
            }else if(curr->left != nullptr && curr->right == nullptr){
                return false;
            }
        }
    }
    return true;
}

bool BinaryTree::search(int value){
    TreeNode* curr = root;
    while(curr != nullptr){
        if(curr->val == value){
            return true;
        }
        if(value < curr->val){
            curr = curr->right;
        }else{
            curr = curr->left;
        }
    }
    return false;
}

void BinaryTree::display(){
    std::queue<TreeNode*> queue1;
    std::queue<TreeNode*> queue2;
    int height = 1;
    int spaces = 16;
    std::swap(queue1, queue2);
    queue1.push(root);
    TreeNode* curr = nullptr;
    while(!(queue1.empty() && queue2.empty())){
        if(queue1.empty()){
            std::swap(queue1, queue2);
            height = height*2;
            std::cout << std::endl;
        }
        curr = queue1.front();
        queue1.pop();
        if(curr != nullptr){
            queue2.push(curr->left);
            queue2.push(curr->right);
            print_n_spaces(spaces/height);
            std::cout << curr->val << " ";
            print_n_spaces(spaces/height);
        }
    }
    std::cout << std::endl;
}

int BinaryTree::get_height() const{
    return height;
}

int BinaryTree::get_size() const{
    return size;
}

int BinaryTree::get_root() const{
    if(!(is_empty())){
        return root->val;
    }
    throw std::out_of_range("Tree is empty");
}

int BinaryTree::get_max() const{
    if(size == 0){
        throw std::out_of_range("Tree is empty");
    }
    TreeNode* curr = root;
    while(curr->left != nullptr){
        curr = curr->left;
    }
    return curr->val;
}

int BinaryTree::get_min() const{
    if(size == 0){
        throw std::out_of_range("Tree is empty");
    }
    TreeNode* curr = root;
    while(curr->right != nullptr){
        curr = curr->right;
    }
    return curr->val;
}

int BinaryTree::get_level(int value) const{
    int stage = 0;
    TreeNode* curr = root;
    while(curr != nullptr){
        if(value == curr->val){
            return stage;
        }
        if(value < curr->val){
            curr = curr->right;
            stage++;
        }else{
            curr = curr->left;
            stage++;
        }
    }
    return -1;
}

int BinaryTree::count_leaves() const{
    int res = 0;
    std::queue<TreeNode*> q;
    TreeNode* curr = nullptr;
    q.push(root);
    while(!(q.empty())){
        curr = q.front();
        q.pop();
        if(!(curr == nullptr)){
            if(curr->right == nullptr && curr->left == nullptr){
                res++;
            }else{
                q.push(curr->right);
                q.push(curr->left);
            }
        }
    }
    return res;
}

int BinaryTree::count_internal_nodes() const{
    return size - count_leaves();
}

int BinaryTree::count_nodes_at_level(int n){
    if(n > height){
        return 0;
    }
    int stage = 0;
    int res = 0;
    std::queue<TreeNode*> q1;
    std::queue<TreeNode*> q2;
    TreeNode* curr = nullptr;
    q1.push(root);
    while(!(q1.empty() && q2.empty())){
        if(q1.empty()){
            if(stage == n){
                return res;
            }
            std::swap(q1, q2);
            stage = stage + 1;
        }
        curr = q1.front();
        q1.pop();
        if(!(curr == nullptr)){
            if(stage == n){
                res++;
            }
            q2.push(curr->left);
            q2.push(curr->right);
        }
    }
    return res;
}

int main(void){
    BinaryTree bin;
    bin.add_value(25);
    bin.add_value(35);
    bin.add_value(30);
    bin.add_value(50);
    bin.add_value(15);
    bin.add_value(20);
    bin.add_value(10);
    BinaryTree bin2 = bin;
    bin2.add_value(100);
    bin2.display();
    std::cout << (bin2 == bin) << std::endl;
    return 0;
}