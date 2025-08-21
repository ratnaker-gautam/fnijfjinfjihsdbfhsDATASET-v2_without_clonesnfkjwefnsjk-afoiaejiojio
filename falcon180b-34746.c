//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: visionary
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_TREE_HEIGHT 100
#define MAX_CHARS 256

typedef struct node{
    int freq;
    int code;
    char ch;
    struct node *left, *right;
}node;

void generate_codes(node *root, char *code, int *code_size, FILE *fp){
    if(root==NULL)
        return;

    if(root->left==NULL && root->right==NULL){
        fprintf(fp,"%c : %s\n",root->ch,code);
        *code_size += strlen(code);
    }

    generate_codes(root->left,code,code_size,fp);
    generate_codes(root->right,code,code_size,fp);
}

void build_tree(char *text, int freq[], int n){
    node *heap[MAX_TREE_HEIGHT];
    int heap_size=0;

    for(int i=0;i<n;i++){
        freq[i]=0;
    }

    for(int i=0;text[i]!='\0';i++){
        freq[text[i]]++;
    }

    for(int i=0;i<n;i++){
        heap[heap_size++] = (node*)malloc(sizeof(node));
        heap[heap_size-1]->freq = freq[i];
        heap[heap_size-1]->ch = text[i];
        heap[heap_size-1]->left = NULL;
        heap[heap_size-1]->right = NULL;
    }

    int code_size=0;
    for(int i=heap_size/2-1;i>=0;i--){
        heapify(heap,i,heap_size);
    }

    node *root = heap[0];

    generate_codes(root, "", &code_size, stdout);
}

void heapify(node **heap, int i, int n){
    int smallest = i;
    int l = 2*i+1;
    int r = 2*i+2;

    if(l<n && heap[l]->freq<heap[smallest]->freq){
        smallest = l;
    }

    if(r<n && heap[r]->freq<heap[smallest]->freq){
        smallest = r;
    }

    if(smallest!=i){
        node *temp = heap[i];
        heap[i] = heap[smallest];
        heap[smallest] = temp;

        heapify(heap,smallest,n);
    }
}

int main(){
    char text[1000];
    int freq[MAX_CHARS];
    int n;

    printf("Enter the text to be compressed:\n");
    scanf("%s",text);

    n=strlen(text);

    build_tree(text,freq,n);

    return 0;
}