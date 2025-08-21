//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: irregular
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_CHAR 256
#define MAX_CODE_LEN 8

typedef struct node_s{
    char ch;
    int freq;
    struct node_s *left,*right;
}node;

void build_tree(char *text,int len,node **root){
    int i,j;
    node *temp[MAX_CHAR];
    for(i=0;i<MAX_CHAR;i++){
        temp[i]=NULL;
    }
    for(i=0;i<len;i++){
        if(text[i]!='\n'){
            temp[text[i]]->freq++;
        }
    }
    for(i=0;i<MAX_CHAR;i++){
        if(temp[i]!=NULL){
            temp[i]->left=temp[i]->right=NULL;
            insert_node(temp[i],*root);
        }
    }
}

void insert_node(node *newnode,node **root){
    node *temp=*root;
    if(*root==NULL){
        *root=newnode;
        return;
    }
    if(newnode->freq<temp->freq){
        newnode->right=temp;
        temp->left=newnode;
        *root=newnode;
    }
    else{
        newnode->left=temp;
        temp->right=newnode;
        *root=temp;
    }
}

void encode(node *root,char *text,FILE *fp){
    int i;
    char code[MAX_CODE_LEN]="";
    node *temp=root;
    for(i=0;i<strlen(text);i++){
        if(text[i]=='\n'){
            fprintf(fp,"%s\n",code);
            code[0]='\0';
        }
        else{
            while(temp->left!=NULL && temp->left->ch!=text[i]){
                temp=temp->right;
            }
            if(temp->left==NULL){
                code[strlen(code)]=0;
                strcat(code,"0");
            }
            else{
                code[strlen(code)]=0;
                strcat(code,"1");
                temp=temp->left;
            }
        }
    }
    if(code[0]!='\0'){
        code[strlen(code)]=0;
        fprintf(fp,"%s\n",code);
    }
}

void decode(node *root,FILE *fp){
    char text[10000]="",ch;
    int i=0;
    while(fscanf(fp,"%c",&ch)!=EOF){
        if(ch=='\n'){
            printf("%s",text);
            text[0]='\0';
        }
        else{
            node *temp=root;
            while(temp->left!=NULL && temp->left->ch!=ch){
                temp=temp->right;
            }
            if(temp->left==NULL){
                strcat(text,"0");
            }
            else{
                strcat(text,"1");
                temp=temp->left;
            }
        }
    }
    printf("%s",text);
}

int main(){
    char text[10000]="",ch;
    int i=0,len;
    printf("Enter the text:");
    while((ch=getchar())!='\n'){
        text[i++]=ch;
    }
    len=i;
    node *root=NULL;
    build_tree(text,len,&root);
    FILE *fp=fopen("text.txt","w");
    encode(root,text,fp);
    fclose(fp);
    fp=fopen("text.txt","r");
    decode(root,fp);
    fclose(fp);
    return 0;
}