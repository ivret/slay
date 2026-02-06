
#ifndef LESSONS_XZ_H
#define LESSONS_XZ_H
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h>
#include <cmath>
// Узел n‑арного дерева
//struct TreeNode {
//    int data;
//    struct ChildNode* firstChild;  // голова списка детей (nullptr, если нет)
//};
//
//struct ChildNode {
//    struct TreeNode* node;         // ссылка на узел‑ребёнка
//    struct ChildNode* next;        // следующий брат в списке (nullptr — конец)
//};
//
//// Узел бинарного дерева
//struct BinaryNode {
//    int val;
//    struct BinaryNode* left;   // первый ребёнок
//    struct BinaryNode* right;  // следующий брат
//};
//
//BinaryNode* naryToBinary(TreeNode* root){
//    if(root == nullptr){
//        return nullptr;
//    }
//    BinaryNode* node_r = new BinaryNode(root->data, nullptr, nullptr);
//    if(root->firstChild != nullptr){
//        node_r->left = naryToBinary(root->firstChild->node);
//        BinaryNode* current = node_r->left;
//        ChildNode* sibling = root->firstChild->next;
//        while (sibling != nullptr){
//            BinaryNode* siblingBin = naryToBinary(sibling->node);
//            current->right = siblingBin;
//            current = siblingBin;
//            sibling = sibling->next;
//        }
//    }
//    return node_r;
//}
//BinaryNode* naryToBinary1(TreeNode* root){
//    if(root == nullptr){
//        return nullptr;
//    }
//    BinaryNode* root_r = new (BinaryNode)(root->data, nullptr, nullptr);
//    if(root->firstChild != nullptr){
//        root_r->left = naryToBinary1(root->firstChild->node);
//        BinaryNode* current =root_r->left;
//        ChildNode* sibling = root->firstChild->next ;
//        while (sibling != nullptr){
//            BinaryNode* sibling_bin = naryToBinary(sibling->node);
//            current->right = sibling_bin;
//            current = sibling_bin;
//            sibling = sibling->next;
//        }
//    }
//    return root_r;
//}
//struct Node1 {
//    int key;
//    Node1* left;
//    Node1* right;
//    bool lthread; // true — left это нить
//    bool rthread; // true — right это нить
//};
//void print(Node1* root){
//   if(root == nullptr){
//       return;
//   }
//   Node1* node = root;
//   while (!node->rthread){
//       node = node->left;
//   }
//   while (node->right != nullptr){
//       std::cout<<node->key;
//       if(node->rthread){
//           node = node->right;
//       }else{
//           node = node->right;
//           while (node->left &&  !node->rthread){
//               node = node->left;
//           }
//       }
//   }
//   std::cout<<node->key;
//}
struct Node {
    int key;
    Node* left;
    Node* right;

    Node(int k) : key(k),left(nullptr),right(nullptr){}
};
std::vector<float> prefix(std::vector<float> &s){
    std::vector<float> pref(s.size()+1,0.0f);
    for (int i = 1; i <= s.size(); ++i) {
        pref[i] = pref[i-1] + s[i-1];
    }
    return pref;
}

int getIndex(std::vector<float> &prefix,int l,int r){
    float bestCost = INT_MAX;
    int bestR = -1;
    for (int k = l; k < r; ++k) {
        float left = prefix[k] - prefix[l];
        float right = prefix[r+1] - prefix[k+1];
        if(std::fabs(left - right) < bestCost){
            bestCost = std::fabs(left - right);
            bestR = k;
        }
    }
    return bestR;
}
Node* buildTree(std::vector<float>& pref,int l,int r){
    if(l > r){
        return nullptr;
    }
    int m = getIndex(pref,l,r);
    Node* node = new Node(m);
    node->left = buildTree( pref,l, m - 1);
    node->right = buildTree(pref, m + 1, r);
    return node;
}
Node* getRoot(std::vector<float>& s){
    std::vector<float> pref(s.size(),0);
    pref = prefix(s);
    return buildTree(pref,0,pref.size()-1);
}
#endif //LESSONS_XZ_H
