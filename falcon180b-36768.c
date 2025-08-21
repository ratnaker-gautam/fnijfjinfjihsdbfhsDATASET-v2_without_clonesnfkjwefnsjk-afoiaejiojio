//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: beginner-friendly
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//Node structure
struct node{
    char data;
    struct node *left;
    struct node *right;
};

//Function to create a new node with the given data
struct node* newNode(char data){
    struct node* node = (struct node*)malloc(sizeof(struct node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

//Function to insert a new node with the given data into the tree
struct node* insert(struct node* root, char data){
    //If the tree is empty, create a new node as the root
    if(root == NULL){
        root = newNode(data);
        return root;
    }

    //Otherwise, traverse the tree to find the correct position to insert the new node
    struct node* temp = root;
    while(1){
        if(data < temp->data){
            //If the left subtree is empty, create a new node as the left child
            if(temp->left == NULL){
                temp->left = newNode(data);
                return root;
            }
            //Otherwise, continue traversing the left subtree
            temp = temp->left;
        }
        else{
            //If the right subtree is empty, create a new node as the right child
            if(temp->right == NULL){
                temp->right = newNode(data);
                return root;
            }
            //Otherwise, continue traversing the right subtree
            temp = temp->right;
        }
    }
}

//Function to perform an inorder traversal of the tree
void inorder(struct node* root){
    if(root == NULL){
        return;
    }
    inorder(root->left);
    printf("%c ", root->data);
    inorder(root->right);
}

//Main function
int main(){
    struct node* root = NULL;

    //Insert nodes into the tree
    root = insert(root, 'A');
    root = insert(root, 'B');
    root = insert(root, 'C');
    root = insert(root, 'D');
    root = insert(root, 'E');

    //Perform an inorder traversal of the tree
    printf("Inorder traversal: ");
    inorder(root);
    printf("\n");

    return 0;
}