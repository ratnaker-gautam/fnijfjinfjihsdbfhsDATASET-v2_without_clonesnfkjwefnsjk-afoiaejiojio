//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: imaginative
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

struct node{
    int data;
    struct node* left;
    struct node* right;
};

struct node* insert(struct node* root, int data){
    if(root == NULL){
        struct node* newNode = (struct node*)malloc(sizeof(struct node));
        newNode->data = data;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }
    if(data <= root->data){
        root->left = insert(root->left, data);
    }
    else{
        root->right = insert(root->right, data);
    }
    return root;
}

int main(){
    struct node* root = NULL;
    root = insert(root, 10);
    root = insert(root, 5);
    root = insert(root, 15);
    root = insert(root, 3);
    root = insert(root, 7);
    root = insert(root, 12);
    root = insert(root, 8);
    root = insert(root, 4);
    root = insert(root, 2);
    root = insert(root, 6);
    root = insert(root, 14);
    root = insert(root, 11);
    root = insert(root, 9);
    printf("Tree is:\n");
    printTree(root);
    return 0;
}

void printTree(struct node* root){
    if(root == NULL){
        return;
    }
    printf("%d\t", root->data);
    printTree(root->left);
    printTree(root->right);
}