

#ifndef LESSONS_TREE_ASD7_RPE_H
#define LESSONS_TREE_ASD7_RPE_H
#include <string>
#include <stack>
bool isSymbol(std::string s){
    if(s.size() == 1){
       if(!isdigit(s[0])){
           return true;
       }
    }
    return false;
}
void getToken(std::string& s, std::vector<std::string>& res){
    int j = 0;
    std::string cur;
    while(j < s.size()) {
        while (j < s.size() && s[j] != ' '){
            cur += s[j];
            j++;
        }
        j++;
        res.push_back(cur);
        cur = "";
    }
}
struct TreeNode {
    int value;
    char op;
    bool isLeaf;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int val):value(val),op('\0'),isLeaf(true),left(nullptr),right(nullptr){}
    TreeNode(char op):value(0),op(op),isLeaf(false),left(nullptr),right(nullptr){}
};


void bildTree(TreeNode*& T,std::string& s) {
    T = nullptr;
    std::vector<std::string> tokens;
    getToken(s,tokens);
    std::stack<TreeNode*> stack;
    for (int i = 0; i < tokens.size(); ++i) {
        if(isSymbol(tokens[i])){
            if(stack.size() >= 2){
                char sym = tokens[i][0];
                TreeNode* node = new TreeNode(sym);
                TreeNode* node_l = stack.top();
                stack.pop();
                TreeNode* node_r = stack.top();
                stack.pop();
                node->right = node_r;
                node->left = node_l;
                stack.push(node);
            }else{
                break;
            }
        }else{
            stack.push(new TreeNode(stoi(tokens[i])));
        }
    }
    T = stack.top();
    stack.pop();
}
void dfs(TreeNode* &t){
    if(t == nullptr){
        return;
    }
    dfs(t->right);
    dfs(t->left);
    if(t->isLeaf){
        std::cout<<t->value<<' ';
    }else{
        std::cout<<t->op<<' ';
    }
}
long long res(TreeNode* t) {
    if (t->isLeaf) {
        return t->value;
    }

    long long leftVal = res(t->left);
    long long rightVal = res(t->right);

    switch (t->op) {
        case '+': return leftVal + rightVal;
        case '-': return leftVal - rightVal;
        case '*': return leftVal * rightVal;
        case 'd': return leftVal / rightVal;
    }
}



#endif //LESSONS_TREE_ASD7_RPE_H
