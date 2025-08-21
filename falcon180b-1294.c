//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: single-threaded
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

#define MAX_CHARS 256
#define MAX_FREQ 10000

struct Node{
    char ch;
    int freq;
    struct Node* left;
    struct Node* right;
};

struct Node* createNode(char ch, int freq){
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if(!newNode)
        exit(0);
    newNode->ch = ch;
    newNode->freq = freq;
    newNode->left = newNode->right = NULL;
    return newNode;
}

struct Node* insert(struct Node* root, char ch, int freq){
    if(root == NULL)
        return createNode(ch, freq);
    if(root->ch == ch)
        root->freq += freq;
    else if(ch < root->ch)
        root->left = insert(root->left, ch, freq);
    else
        root->right = insert(root->right, ch, freq);
    return root;
}

struct Node* buildTree(char text[], int n){
    struct Node* root = NULL;
    for(int i=0; i<n; i++){
        root = insert(root, text[i], 1);
    }
    return root;
}

void encode(struct Node* root, char text[], int n){
    struct Node* curr = root;
    for(int i=0; i<n; i++){
        if(curr->left == NULL && curr->right == NULL){
            printf("%c", curr->ch);
            curr = root;
        }
        else if(curr->left == NULL){
            curr = curr->right;
        }
        else if(curr->right == NULL){
            curr = curr->left;
        }
        else{
            if(curr->left->freq > curr->right->freq)
                curr = curr->left;
            else
                curr = curr->right;
        }
    }
}

void decode(struct Node* root, char text[], int n){
    struct Node* curr = root;
    for(int i=0; i<n; i++){
        if(curr->left == NULL && curr->right == NULL){
            printf("%c", curr->ch);
            curr = root;
        }
        else if(text[i] == '0'){
            curr = curr->left;
        }
        else{
            curr = curr->right;
        }
    }
}

int main(){
    char text[] = "Huffman coding algorithm";
    int n = strlen(text);
    struct Node* root = buildTree(text, n);
    printf("Huffman codes:\n");
    encode(root, text, n);
    printf("\n");
    printf("Decoded text:\n");
    decode(root, text, n);
    return 0;
}