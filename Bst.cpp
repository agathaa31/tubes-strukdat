#include "Bst.h"

// I.S. sembarang. F.S. root menunjuk tree kosong.
void createTree(adrNode &root) { root = NULL; }

// I.S. P adalah parent yang valid di MLL.
// F.S. node BST baru yang menunjuk ke P dikembalikan.
adrNode alokasiNode(elmParent *P) {
    return new Node{P->info.nim, P, NULL, NULL};
}

// I.S. root merupakan BST dan N adalah node baru.
// F.S. N ditempatkan sesuai urutan NIM; duplikat tidak dimasukkan.
void insertNode(adrNode &root, adrNode N) {
    if (root == NULL) {
        root = N;
    } else if (N->nim < root->nim) {
        insertNode(root->left, N);
    } else if (N->nim > root->nim) {
        insertNode(root->right, N);
    } else {
        cout << "NIM sudah ada di BST. Node duplikat tidak dimasukkan." << endl;
        delete N;
    }
}

// I.S. root merupakan BST.
// F.S. alamat node dengan NIM yang dicari dikembalikan, atau NULL.
adrNode findNode(adrNode root, string nim) {
    if (root == NULL || root->nim == nim) return root;
    if (nim < root->nim) return findNode(root->left, nim);
    return findNode(root->right, nim);
}

// I.S. root merupakan BST.
// F.S. node dengan NIM terkait terhapus jika ditemukan.
void deleteNode(adrNode &root, string nim) {
    if (root == NULL) {
        // Tidak ada node yang perlu dihapus.
    } else if (nim < root->nim) {
        deleteNode(root->left, nim);
    } else if (nim > root->nim) {
        deleteNode(root->right, nim);
    } else if (root->left != NULL && root->right != NULL) {
        adrNode s = findMin(root->right);
        root->nim = s->nim;
        root->pMLL = s->pMLL;
        deleteNode(root->right, s->nim);
    } else {
        adrNode hapus = root;
        if (root->left != NULL) root = root->left;
        else root = root->right;
        delete hapus;
    }
}

// I.S. root merupakan BST. F.S. NIM tampil berurutan menaik.
void printInOrder(adrNode root) {
    if (root != NULL) {
        printInOrder(root->left);
        cout << root->nim << " ";
        printInOrder(root->right);
    }
}

// I.S. root merupakan BST. F.S. NIM tampil dalam urutan pre-order.
void printPreOrder(adrNode root) {
    if (root != NULL) {
        cout << root->nim << " ";
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

// I.S. root merupakan BST. F.S. NIM tampil dalam urutan post-order.
void printPostOrder(adrNode root) {
    if (root != NULL) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        cout << root->nim << " ";
    }
}

// I.S. root merupakan BST. F.S. node dengan NIM terkecil dikembalikan.
adrNode findMin(adrNode root) {
    while (root != NULL && root->left != NULL) root = root->left;
    return root;
}

// I.S. root merupakan BST. F.S. node dengan NIM terbesar dikembalikan.
adrNode findMax(adrNode root) {
    while (root != NULL && root->right != NULL) root = root->right;
    return root;
}

// I.S. root merupakan BST. F.S. tinggi tree dikembalikan (tree kosong = -1).
int getHeight(adrNode root) {
    if (root == NULL) return -1;
    int l = getHeight(root->left);
    int r = getHeight(root->right);
    return 1 + (l > r ? l : r);
}

// I.S. root merupakan BST. F.S. jumlah node tree dikembalikan.
int countNode(adrNode root) {
    if (root == NULL) return 0;
    return 1 + countNode(root->left) + countNode(root->right);
}

// I.S. tree dan NIM terdefinisi.
// F.S. status hadir berubah menjadi true jika peserta ditemukan dan belum hadir.
void checkInPesertaBST(adrNode root, string nim) {
    adrNode N = findNode(root, nim);
    if (N == NULL) {
        cout << "Peserta tidak ditemukan." << endl;
    } else if (N->pMLL == NULL) {
        cout << "Data peserta pada MLL tidak valid." << endl;
    } else if (N->pMLL->info.isHadir) {
        cout << "Peserta sudah check-in sebelumnya." << endl;
        showSesiPeserta(N->pMLL);
    } else {
        N->pMLL->info.isHadir = true;
        cout << "Check-in berhasil." << endl;
        showSesiPeserta(N->pMLL);
    }
}
