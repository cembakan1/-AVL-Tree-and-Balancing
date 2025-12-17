#include <algorithm>
#include <iostream>
using namespace std;

struct AVLNode {
    int data;
    AVLNode* left, * right;
    int height;
    AVLNode(int val) : data(val), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    int getHeight(AVLNode* node) {
        if (node == nullptr) return 0;
        return node->height;
    }

    int getBalance(AVLNode* node) {
        if (node == nullptr) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }
    AVLNode* rightRotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

        return x;
    }

    AVLNode* leftRotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

        return y;
    }

    AVLNode* insert(AVLNode* node, int val) {
        if (node == nullptr) return new AVLNode(val);
        if (val < node->data) node->left = insert(node->left, val);
        else if (val > node->data) node->right = insert(node->right, val);
        else return node;

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));

        int balance = getBalance(node);

        if (balance > 1 && val < node->left->data) return rightRotate(node);
        if (balance < -1 && val > node->right->data) return leftRotate(node);
        if (balance > 1 && val > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && val < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    void inorder(AVLNode* node) {
        if (node != nullptr) {
            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
    }

public:
    AVLTree() : root(nullptr) {}

    void Insert(int val) { root = insert(root, val); }

    int GetHeight() { return getHeight(root); }
    void PrintInorder() {
        cout << "AVL Sirali: ";
        inorder(root);
        cout << endl;
    }
};

int main() {
    AVLTree avl;
    cout << "      SORU 2: AVL AGACI DENGELEME TESTI          " << endl;

    int veriler[] = { 10, 20, 30, 40, 50, 60, 70 };
    int elemanSayisi = 7;

    cout << "\n[1] VERILER SIRALI OLARAK EKLENIYOR..." << endl;
    cout << "Eklenecek Veriler: 10, 20, 30, 40, 50, 60, 70" << endl;

    for (int i : veriler) {
        avl.Insert(i);
        cout << i << " eklendi. (Aktuel Kok Yuksekligi: " << avl.GetHeight() << ")" << endl;
    }

    cout << "\n[2] SIRALAMA KONTROLU (Inorder):" << endl;
    avl.PrintInorder();

    cout << "\n[3] DENGE VE YUKSEKLIK KONTROLU:" << endl;

    int olculenYukseklik = avl.GetHeight();
    cout << "AVL Agacinin Yuksekligi: " << olculenYukseklik << endl;
    if (olculenYukseklik <= 4) {
        cout << "SONUC: BASARILI! Agac dengeli (Height " << olculenYukseklik << " < " << elemanSayisi << ")" << endl;
    }
    else {
        cout << "SONUC: BASARISIZ! Agac dengelenmemis." << endl;
    }

    cout << "\n[4] TERS VERI EKLEME (5, 4, 3) - Sol Rotasyon Testi" << endl;
    avl.Insert(5);
    avl.Insert(4);
    avl.Insert(3);

    avl.PrintInorder();
    cout << "Yeni Yukseklik: " << avl.GetHeight() << endl;

    return 0;
}