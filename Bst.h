#ifndef BST_H
#define BST_H
#include "Mll.h"

struct Node { string nim; elmParent *pMLL; Node *left, *right; };
typedef Node* adrNode;

// I.S. sembarang. F.S. tree kosong
void createTree(adrNode &root);
adrNode alokasiNode(elmParent *P);
// I.S. tree terdefinisi. F.S. node masuk sesuai NIM (dibandingkan sebagai teks)
void insertNode(adrNode &root, adrNode N);
adrNode findNode(adrNode root, string nim);
// I.S. tree terdefinisi. F.S. node ber-NIM tersebut terhapus jika ada
void deleteNode(adrNode &root, string nim);
// I.S. tree terdefinisi. F.S. isi tree tampil
void printInOrder(adrNode root);
void printPreOrder(adrNode root);
void printPostOrder(adrNode root);
// findMin/findMax: NULL jika tree kosong
adrNode findMin(adrNode root);
adrNode findMax(adrNode root);
int getHeight(adrNode root);
int countNode(adrNode root);
// I.S. tree terdefinisi. F.S. peserta ditandai hadir, sesinya tampil
void checkInPesertaBST(adrNode root, string nim);
#endif
