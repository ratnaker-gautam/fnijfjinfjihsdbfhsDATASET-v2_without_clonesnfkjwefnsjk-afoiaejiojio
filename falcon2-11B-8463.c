//Falcon2-11B DATASET v1.0 Category: Binary search trees ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int key;
    struct node *left, *right;
} Node;

Node* newNode(int key) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node* insert(Node* node, int key) {
    if (node == NULL) {
        return newNode(key);
    }
    if (key < node->key) {
        node->left = insert(node->left, key);
    } else if (key > node->key) {
        node->right = insert(node->right, key);
    }
    return node;
}

void inorder(Node* node) {
    if (node!= NULL) {
        inorder(node->left);
        printf("%d ", node->key);
        inorder(node->right);
    }
}

int main() {
    Node* root = NULL;
    root = insert(root, 10);
    root = insert(root, 5);
    root = insert(root, 15);
    root = insert(root, 3);
    root = insert(root, 7);
    root = insert(root, 20);
    root = insert(root, 4);
    root = insert(root, 12);
    root = insert(root, 16);
    root = insert(root, 8);
    root = insert(root, 17);
    root = insert(root, 22);
    root = insert(root, 9);
    root = insert(root, 18);
    root = insert(root, 19);
    root = insert(root, 25);
    root = insert(root, 1);
    root = insert(root, 13);
    root = insert(root, 2);
    root = insert(root, 11);
    root = insert(root, 14);
    root = insert(root, 6);
    root = insert(root, 21);
    root = insert(root, 23);
    root = insert(root, 24);
    root = insert(root, 26);
    root = insert(root, 27);
    root = insert(root, 28);
    root = insert(root, 29);
    root = insert(root, 30);
    root = insert(root, 31);
    root = insert(root, 32);
    root = insert(root, 33);
    root = insert(root, 34);
    root = insert(root, 35);
    root = insert(root, 36);
    root = insert(root, 37);
    root = insert(root, 38);
    root = insert(root, 39);
    root = insert(root, 40);
    root = insert(root, 41);
    root = insert(root, 42);
    root = insert(root, 43);
    root = insert(root, 44);
    root = insert(root, 45);
    root = insert(root, 46);
    root = insert(root, 47);
    root = insert(root, 48);
    root = insert(root, 49);
    root = insert(root, 50);
    root = insert(root, 51);
    root = insert(root, 52);
    root = insert(root, 53);
    root = insert(root, 54);
    root = insert(root, 55);
    root = insert(root, 56);
    root = insert(root, 57);
    root = insert(root, 58);
    root = insert(root, 59);
    root = insert(root, 60);
    root = insert(root, 61);
    root = insert(root, 62);
    root = insert(root, 63);
    root = insert(root, 64);
    root = insert(root, 65);
    root = insert(root, 66);
    root = insert(root, 67);
    root = insert(root, 68);
    root = insert(root, 69);
    root = insert(root, 70);
    root = insert(root, 71);
    root = insert(root, 72);
    root = insert(root, 73);
    root = insert(root, 74);
    root = insert(root, 75);
    root = insert(root, 76);
    root = insert(root, 77);
    root = insert(root, 78);
    root = insert(root, 79);
    root = insert(root, 80);
    root = insert(root, 81);
    root = insert(root, 82);
    root = insert(root, 83);
    root = insert(root, 84);
    root = insert(root, 85);
    root = insert(root, 86);
    root = insert(root, 87);
    root = insert(root, 88);
    root = insert(root, 89);
    root = insert(root, 90);
    root = insert(root, 91);
    root = insert(root, 92);
    root = insert(root, 93);
    root = insert(root, 94);
    root = insert(root, 95);
    root = insert(root, 96);
    root = insert(root, 97);
    root = insert(root, 98);
    root = insert(root, 99);
    root = insert(root, 100);
    inorder(root);
    return 0;
}