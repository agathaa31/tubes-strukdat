#ifndef BST_H
#define BST_H

#include "Mll.h"

struct Node {
    string nim;
    elmParent *pMLL;
    Node *left, *right;
};
typedef Node* adrNode;

// I.S. sembarang. F.S. tree kosong.
void createTree(adrNode &root);
adrNode alokasiNode(elmParent *P);
// I.S. tree terdefinisi dan N merupakan node baru.
// F.S. N masuk ke BST berdasarkan NIM; NIM duplikat tidak dimasukkan.
void insertNode(adrNode &root, adrNode N);
// I.S. root merupakan BST. F.S. node dengan NIM terkait dikembalikan, atau NULL.
adrNode findNode(adrNode root, string nim);
// I.S. tree terdefinisi. F.S. node ber-NIM tersebut terhapus jika ditemukan.
void deleteNode(adrNode &root, string nim);
// I.S. tree terdefinisi. F.S. seluruh isi tree ditampilkan.
void printInOrder(adrNode root);
void printPreOrder(adrNode root);
void printPostOrder(adrNode root);
// I.S. tree terdefinisi. F.S. alamat node minimum/maksimum dikembalikan;
//      NULL jika tree kosong.
adrNode findMin(adrNode root);
adrNode findMax(adrNode root);
int getHeight(adrNode root);
int countNode(adrNode root);
// I.S. tree dan NIM terdefinisi. F.S. peserta ditandai hadir jika ditemukan.
void checkInPesertaBST(adrNode root, string nim);

#endif
