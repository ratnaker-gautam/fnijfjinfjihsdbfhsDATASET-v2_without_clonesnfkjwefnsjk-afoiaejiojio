//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Claude Shannon
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#include<stdbool.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 20

struct node{
    char word[MAX_WORD_LENGTH];
    int freq;
    struct node* next;
};

struct node* hashTable[MAX_WORDS];

void initHashTable(){
    for(int i=0;i<MAX_WORDS;i++){
        hashTable[i]=NULL;
    }
}

int hash(char* word){
    int sum=0;
    int len=strlen(word);
    for(int i=0;i<len;i++){
        sum+=tolower(word[i]);
    }
    return sum%MAX_WORDS;
}

void insert(char* word){
    int index=hash(word);
    struct node* temp=hashTable[index];
    struct node* newNode=malloc(sizeof(struct node));
    strcpy(newNode->word,word);
    newNode->freq=1;
    newNode->next=NULL;
    if(temp==NULL){
        hashTable[index]=newNode;
    }
    else{
        while(temp->next!=NULL){
            temp=temp->next;
        }
        temp->next=newNode;
    }
}

void display(FILE* fp){
    for(int i=0;i<MAX_WORDS;i++){
        struct node* temp=hashTable[i];
        while(temp!=NULL){
            fprintf(fp,"%s %d\n",temp->word,temp->freq);
            temp=temp->next;
        }
    }
}

int main(){
    initHashTable();
    char word[MAX_WORD_LENGTH];
    FILE* fp=fopen("input.txt","r");
    while(fscanf(fp,"%s",word)!=EOF){
        insert(word);
    }
    fclose(fp);
    display(stdout);
    return 0;
}