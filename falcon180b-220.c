//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: expert-level
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define TRUE 1
#define FALSE 0

//Node for creating Huffman Tree
struct Node{
    char ch;
    int freq;
    struct Node* left;
    struct Node* right;
};

//Comparator function for sorting nodes based on frequency
int compare(struct Node* a, struct Node* b){
    return a->freq - b->freq;
}

//Function for creating Huffman Tree
struct Node* createTree(char *text, int n){
    int i, j;
    struct Node *node = (struct Node*)malloc(n*sizeof(struct Node));
    for(i=0; i<n; i++){
        node[i].ch = text[i];
        node[i].freq = 0;
        node[i].left = NULL;
        node[i].right = NULL;
    }
    for(i=0; i<n-1; i++){
        for(j=i+1; j<n; j++){
            if(node[i].freq < node[j].freq){
                struct Node temp = node[i];
                node[i] = node[j];
                node[j] = temp;
            }
        }
    }
    return node;
}

//Function for generating Huffman Codes
void generateCode(struct Node* node, char* code, int depth){
    if(node == NULL || node->left == NULL && node->right == NULL){
        printf("%c %s\n", node->ch, code);
        return;
    }
    generateCode(node->left, code, depth+1);
    generateCode(node->right, code, depth+1);
}

//Function for compressing the text using Huffman Codes
void compressText(char* text, int n, char* code){
    int i, j;
    char compressed[n];
    for(i=0; i<n; i++){
        for(j=0; j<strlen(code); j++){
            if(text[i] == code[j]){
                compressed[i] = j+48;
                break;
            }
        }
    }
    printf("Compressed Text: ");
    for(i=0; i<n; i++){
        printf("%c", compressed[i]);
    }
}

//Main function
int main(){
    char text[100] = "Huffman Coding Example";
    int n = strlen(text);
    struct Node* tree = createTree(text, n);
    generateCode(tree, "", 0);
    char code[n];
    strcpy(code, "");
    int i;
    for(i=0; i<n; i++){
        strcat(code, code[i]);
    }
    printf("\nHuffman Codes:\n");
    for(i=0; i<n; i++){
        printf("%c %s\n", text[i], code[i]);
    }
    compressText(text, n, code);
    return 0;
}