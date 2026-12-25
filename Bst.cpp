#include "Bst.h"

void createTree(adrNode &root) { root = NULL; }
adrNode alokasiNode(elmParent *P) { return new Node{P->info.nim, P, NULL, NULL}; }

void insertNode(adrNode &root, adrNode N) {
    if (root == NULL) root = N;
    else if (N->nim < root->nim) insertNode(root->left, N);
    else insertNode(root->right, N);
}
adrNode findNode(adrNode root, string nim) {
    if (root == NULL || root->nim == nim) return root;
    if (nim < root->nim) return findNode(root->left, nim);
    return findNode(root->right, nim);
}
void deleteNode(adrNode &root, string nim) {
    if (root == NULL) return;
    if (nim < root->nim) deleteNode(root->left, nim);
    else if (nim > root->nim) deleteNode(root->right, nim);
    else if (root->left != NULL && root->right != NULL) {
        adrNode s = findMin(root->right);
        root->nim = s->nim;
        root->pMLL = s->pMLL;
        deleteNode(root->right, s->nim);
    } else {
        adrNode hapus = root;
        root = (root->left != NULL) ? root->left : root->right;
        delete hapus;
    }
}
void printInOrder(adrNode root) {
    if (root != NULL) {
        printInOrder(root->left);
        cout << root->nim << " ";
        printInOrder(root->right);
    }
}
void printPreOrder(adrNode root) {
    if (root != NULL) {
        cout << root->nim << " ";
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}
void printPostOrder(adrNode root) {
    if (root != NULL) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        cout << root->nim << " ";
    }
}
adrNode findMin(adrNode root) {
    while (root != NULL && root->left != NULL) root = root->left;
    return root;
}
adrNode findMax(adrNode root) {
    while (root != NULL && root->right != NULL) root = root->right;
    return root;
}
int getHeight(adrNode root) {
    if (root == NULL) return -1;
    int l = getHeight(root->left), r = getHeight(root->right);
    return 1 + (l > r ? l : r);
}
int countNode(adrNode root) {
    if (root == NULL) return 0;
    return 1 + countNode(root->left) + countNode(root->right);
}
void checkInPesertaBST(adrNode root, string nim) {
    adrNode N = findNode(root, nim);
    if (N == NULL) cout << "Peserta tidak ditemukan." << endl;
    else {
        N->pMLL->info.isHadir = true;
        showSesiPeserta(N->pMLL);
    }
}
