//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: Linus Torvalds
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 100

typedef struct{
    char *key;
    int value;
}HashTable;

HashTable *createTable(int size){
    HashTable *table = (HashTable*)malloc(sizeof(HashTable)*size);
    if(!table){
        printf("Error: Could not allocate memory\n");
        exit(1);
    }
    for(int i=0;i<size;i++){
        table[i].key = NULL;
        table[i].value = 0;
    }
    return table;
}

int hashFunction(char *key,int size){
    int hash = 0;
    for(int i=0;i<strlen(key);i++){
        hash = (hash*31 + key[i])%size;
    }
    return hash;
}

int searchTable(HashTable *table,char *key){
    int size = MAX_SIZE;
    int hash = hashFunction(key,size);
    int i = hash;
    while(table[i].key!= NULL){
        if(strcmp(key,table[i].key) == 0){
            return table[i].value;
        }
        i = (i+1)%size;
    }
    return -1;
}

int main(){
    HashTable *table = createTable(MAX_SIZE);
    char *key = "Linus Torvalds";
    int value = 42;
    int index = searchTable(table,key);
    if(index == -1){
        printf("Key not found\n");
    }else{
        printf("Value for key %s is %d\n",key,value);
    }
    return 0;
}