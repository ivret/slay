

#ifndef LESSONS_TREE_CLASSIC_H
#define LESSONS_TREE_CLASSIC_H

#include <iostream>

using T = int;
struct Node{
    T data;
    Node *left;
    Node *right;
    Node(T data): data(data), left(nullptr), right(nullptr){}
};
struct Tree{
    Node* root;
    int N;
    Tree():root(nullptr),N(0){}
};

void insert(Tree* t,T val){
    Node* node = new Node(val);
    if(t->root == nullptr){
        t->root = node;
        t->N++;
        return;
    }
    Node* cur = t->root;
    while(true){
        if(cur->data > val){
            if(cur->left == nullptr){
                cur->left = node;
                break;
            }else{
                cur = cur->left;
            }
        }else if(cur->data < val){
            if(cur->right == nullptr){
                cur->right = node;
                break;
            }else{
                cur = cur->right;
            }
        }else{
            delete node;
            return;
        }
    }
    t->N++;
}
bool find(Tree* t,int val){
    Node* cur = t->root;
    while(true){
        if(cur->data == val){
            return true;
        }
        if(val > cur->data){
            if(cur->right == nullptr){
                return false;
            }
            cur = cur->right;
        }else{
            if(cur->left == nullptr){
                return false;
            }
            cur = cur->left;
        }
    }
}
bool isEmpty(Tree* t){
    return t->N  == 0;
}

void remove(Tree* t,T val){
    if(!t->root){
        return;
    }
    Node* cur = t->root;
    Node* parent = nullptr;
    while(true){
        if(cur->data == val){
            break;
        }
        if(val > cur->data){
            parent = cur;
            cur = cur->right;
        }else{
            parent = cur;
            cur = cur->left;
        }
    }
    if(!cur){
        return;
    }
    if(cur->right == nullptr && cur->left == nullptr){
        if(parent == nullptr){
            t->root = nullptr;
        }else if(parent->left == cur){
            parent->left = nullptr;
        }else if(parent->right == cur){
            parent->right = nullptr;
        }
        delete cur;
        t->N--;
    }

    else if((!cur->right && cur->left) || (cur->right && !cur->left)){
        Node* child = (cur->right == nullptr ? cur->left:cur->right);
        if(parent == nullptr){
            t->root = child;
        }else if(parent->left == cur){
            parent->left = child;
        }else if(parent->right == cur){
            parent->right = child;
        }
        delete cur;
        t->N--;
    }
    else{
        Node* temp = cur->right;
        Node* temp1 = cur;
        while (temp->left != nullptr){
            temp1  = temp;
            temp = temp->left;
        }
        // копируем данные преемника
        cur->data = temp->data;

        // подставляем его правого ребёнка на место temp
        if (temp1->left == temp)
            temp1->left = temp->right;
        else
            temp1->right = temp->right;

        delete temp;
        t->N--;
    }
}

int height(Node* t){
    if(t == nullptr){
        return 0;
    }
    int left_h = height(t->left);
    int right_h = height(t->right);
    return std::max(left_h,right_h)+1;
}
void dfs(Node* t){
    if(!t){
        return;
    }
    dfs(t->left);
    std::cout<<t->data<< ' ';
    dfs(t->right);
}
void destroyTree(Node* t){
    if(!t){
        return;
    }
    destroyTree(t->left);
    destroyTree(t->right);
    delete t;
}

#endif //LESSONS_TREE_CLASSIC_H
