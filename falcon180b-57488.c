//Falcon-180B DATASET v1.0 Category: Memory management ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100 // maximum size of the memory block

// linked list node structure
typedef struct node {
    int size;
    char *data;
    struct node *next;
} Node;

Node *freeList = NULL; // initialize the free list

void init() {
    freeList = (Node*)malloc(sizeof(Node));
    freeList->size = MAX_SIZE;
    freeList->data = (char*)malloc(MAX_SIZE);
    freeList->next = NULL;
}

void *myMalloc(int size) {
    Node *cur = freeList;
    while (cur!= NULL) {
        if (cur->size >= size) {
            void *ret = (void*)(cur->data + sizeof(int));
            cur->size -= size + sizeof(int);
            cur->data += size + sizeof(int);
            return ret;
        }
        cur = cur->next;
    }
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->size = size + sizeof(int);
    newNode->data = (char*)malloc(newNode->size);
    newNode->next = freeList;
    freeList = newNode;
    void *ret = (void*)(newNode->data + sizeof(int));
    return ret;
}

void myFree(void *ptr) {
    if (ptr == NULL)
        return;
    Node *cur = freeList;
    while (cur!= NULL) {
        if (cur->data == (char*)ptr) {
            if (cur->size == MAX_SIZE) {
                free(cur->data);
                free(cur);
                cur = freeList;
                freeList = cur->next;
            } else {
                cur->size += sizeof(int);
                cur->data -= sizeof(int);
            }
            return;
        }
        cur = cur->next;
    }
}

int main() {
    init();
    char* str1 = (char*)myMalloc(10);
    char* str2 = (char*)myMalloc(20);
    char* str3 = (char*)myMalloc(30);
    strcpy(str1, "Hello");
    strcpy(str2, "World");
    strcpy(str3, "How are you?");
    printf("%s\n", str1);
    printf("%s\n", str2);
    printf("%s\n", str3);
    myFree(str1);
    myFree(str2);
    myFree(str3);
    return 0;
}