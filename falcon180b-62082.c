//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#define MAX 1000000

struct node{
    char word[50];
    int count;
    struct node *next;
};

struct node *table[MAX];

void insert(char *word){
    int i,j;
    struct node *newnode,*temp;
    newnode=(struct node*)malloc(sizeof(struct node));
    strcpy(newnode->word,word);
    newnode->count=1;
    newnode->next=NULL;
    if(table[hash(word)]==NULL){
        table[hash(word)]=newnode;
    }
    else{
        temp=table[hash(word)];
        while(temp->next!=NULL){
            temp=temp->next;
        }
        temp->next=newnode;
    }
}

void search(char *word){
    int i,j;
    struct node *temp;
    i=hash(word);
    temp=table[i];
    while(temp!=NULL){
        if(strcmp(temp->word,word)==0){
            printf("%s : %d\n",temp->word,temp->count);
        }
        temp=temp->next;
    }
}

int hash(char *word){
    int sum=0;
    int i;
    for(i=0;i<strlen(word);i++){
        sum+=tolower(word[i])*i;
    }
    return sum%MAX;
}

int main(){
    int i;
    for(i=0;i<MAX;i++){
        table[i]=NULL;
    }
    insert("apple");
    insert("banana");
    insert("cherry");
    search("apple");
    search("banana");
    search("cherry");
    search("orange");
    return 0;
}