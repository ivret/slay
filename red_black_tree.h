
#ifndef LESSONS_RED_BLACK_TREE_H
#define LESSONS_RED_BLACK_TREE_H
using T = int;
struct Node{
    T val;
    Node* left;
    Node* right;
    Node*parent;
    bool color;//по умолчанию красный
    Node(T val):val(val),left(nullptr),right(nullptr),parent(nullptr),color(true){}
};

void rotateLeft(Node*& root, Node* x){
    Node* y = x->right;
    x->right = y->left;

    if(y->left != nullptr){
        y->left->parent = x;
    }
    y->parent = x->parent;
    if(x->parent== nullptr){
        root = y;
    }else if(x->parent->left == x){
        x->parent->left = y;
    }else{
        x->parent->right = y;
    }
    y->left = x;
    x->parent = y;
}
void rotateRight(Node*& root,Node* x){
    Node* y = x->left;
    x->left = y->right;
    if(y->right != nullptr){
        y->right->parent = x;
    }
    y->parent = x->parent;
    if(x->parent== nullptr){
        root = y;
    }else if(x->parent->left == x){
        x->parent->left = y;
    }else{
        x->parent->right = y;
    }
    y->right = x;
    x->parent = y;
}
void fix_delete(Node*& root,Node* node,Node* parent){
    while(node != root && !node->color) {
        if(node == parent->left) {
            Node *uncle = parent->right;
            //брат красный
            if (uncle->color) {
                uncle->color = false;
                parent->color = true;
                rotateLeft(root, parent);
                uncle = parent->right;
            }if((uncle->left && !uncle->left->color)&&(uncle->right && !uncle->right->color)) {
                uncle->color = true;
                node = parent;
                parent = node->parent;
            }else{
                // Случай 3: правый ребёнок брата чёрный, левый красный
                if (!uncle->right || uncle->right->color == false) {
                    uncle->left->color = false;
                    uncle->color = true;
                    rotateRight(root, uncle);
                    uncle = parent->right;
                }
                // Случай 4: правый ребёнок брата красный
                uncle->color = parent->color;
                parent->color = false;
                uncle->right->color = false;
                rotateLeft(root, parent);
                break;
            }
        }else{
            Node *uncle = parent->left;
            //брат красный
            if (uncle->color) {
                uncle->color = false;
                parent->color = true;
                rotateLeft(root, parent);
                uncle = parent->left;
            }if((uncle->left && !uncle->left->color)&&(uncle->right && !uncle->right->color)) {
                uncle->color = true;
                node = parent;
                parent = node->parent;
            }else{
                // Случай 3: правый ребёнок брата чёрный, левый красный
                if (!uncle->right || uncle->right->color == false) {
                    uncle->right->color = false;
                    uncle->color = true;
                    rotateRight(root, uncle);
                    uncle = parent->left;
                }
                // Случай 4: правый ребёнок брата красный
                uncle->color = parent->color;
                parent->color = false;
                uncle->left->color = false;
                rotateLeft(root, parent);
                break;
            }
        }
    }
    root->color = false;
}
void remove(T val, Node*& root) {
    Node* res = root;
    // Поиск узла
    while (res != nullptr && res->val != val) {
        if (res->val > val) {
            res = res->left;
        } else {
            res = res->right;
        }
    }

    if (!res) {
        std::cout << "элемент не найден";
        return;
    }

    bool col = res->color;  // Цвет удаляемого узла
    Node* replacement = nullptr;  // Узёл, который займёт место удалённого

    // Случай 1: узел — лист (нет детей)
    if (res->left == nullptr && res->right == nullptr) {
        replacement = nullptr;
        if (root == res) {
            root = nullptr;
        } else {
            if (res->parent->left == res) {
                res->parent->left = nullptr;
            } else {
                res->parent->right = nullptr;
            }
        }
        delete res;
    }
        // Случай 2: только левый ребёнок
    else if (res->left && res->right == nullptr) {
        replacement = res->left;
        if (root == res) {
            root = res->left;
            root->parent = nullptr;
        } else {
            if (res->parent->left == res) {
                res->parent->left = res->left;
            } else {
                res->parent->right = res->left;
            }
            res->left->parent = res->parent;
        }
        delete res;
    }
        // Случай 3: только правый ребёнок
    else if (res->right && res->left == nullptr) {
        replacement = res->right;
        if (root == res) {
            root = res->right;
            root->parent = nullptr;
        } else {
            if (res->parent->left == res) {
                res->parent->left = res->right;
            } else {
                res->parent->right = res->right;
            }
            res->right->parent = res->parent;
        }
        delete res;
    }
        // Случай 4: два ребёнка — находим successor
    else {
        Node* cur = res->right;
        while (cur->left != nullptr) {
            cur = cur->left;
        }

        res->val = cur->val;  // Копируем значение
        col = cur->color;     // Цвет удаляемого листа
        replacement = cur->right;

        // Удаляем successor
        if (cur->parent->left == cur) {
            cur->parent->left = cur->right;
        } else {
            cur->parent->right = cur->right;
        }
        if (cur->right) {
            cur->right->parent = cur->parent;
        }
        delete cur;
    }

    // Балансировка, если удалённый узел был чёрным
    if (!col && replacement) {
        fix_delete(root, replacement, replacement->parent);
    } else if (!col && !replacement) {
        // Если удаляли чёрный лист, replacement == nullptr
        fix_delete(root, nullptr, res->parent);
    }
}
void insert(Node*& t,T val) {
    Node *node = new Node(val);
    if (t == nullptr) {
        t = node;
        node->color = false;
        return;
    }
    Node *temp = t;
    while (true) {
        if (temp->val > val) {
            if (temp->left == nullptr) {
                temp->left = node;
                node->parent = temp;
                break;
            } else {
                temp = temp->left;
            }
        } else if (temp->val < val) {
            if (temp->right == nullptr) {
                temp->right = node;
                node->parent = temp;
                break;
            } else {
                temp = temp->right;
            }
        } else {
            delete node;
            return;
        }
    }

    while (node != t && node->parent->color) {
        Node *parent = node->parent;
        Node *grand = parent->parent;
        if (!grand) break;
        Node *uncle = (parent == grand->left) ? grand->right : grand->left;
        bool uncleIsRed = (uncle != nullptr && uncle->color);
        if (uncleIsRed) {
            parent->color = false;
            uncle->color = false;
            grand->color = true;
            node = grand;
            continue;
        } else {
            if (parent == grand->left) {
                //LR случай
                if (node == parent->right) {
                    rotateLeft(t,parent);
                    node = node->parent;
                    parent = node->parent;
                    if (parent == nullptr) break;  // Выходим, если достигли корня
                    grand = parent->parent;
                }
                //LL
                rotateRight(t,grand);
                parent->color = false;
                grand->color = true;
            }
                // правая ветка
            else if (parent == grand->right) {
                //RL
                if (node == parent->left) {
                    rotateRight(t,parent);
                    node = node->parent;
                    parent = node->parent;
                    if (parent == nullptr) break;  // Выходим, если достигли корня
                    grand = parent->parent;
                }
                //RR
                rotateLeft(t,grand);
                parent->color = false;
                grand->color = true;
            }

        }
        node = grand;
    }
    t->color = false;
}
void dfs(Node* t){
    if(!t){
        return;
    }
    dfs(t->left);
    std::cout<<t->val<<" - "<<t->color<<std::endl;
    dfs(t->right);
}
#endif //LESSONS_RED_BLACK_TREE_H
