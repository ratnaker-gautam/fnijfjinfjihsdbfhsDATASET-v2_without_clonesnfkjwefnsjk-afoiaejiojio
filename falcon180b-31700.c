//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>

#define MAX_SIZE 1000

typedef struct {
    char name[20];
    int size;
} block;

int top = -1;
block heap[MAX_SIZE];

void init() {
    top = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        heap[i].size = 0;
    }
}

void display() {
    printf("\nBlock\tSize\n");
    for (int i = 0; i <= top; i++) {
        printf("%s\t%d\n", heap[i].name, heap[i].size);
    }
}

void addBlock(char name[], int size) {
    if (top == MAX_SIZE - 1) {
        printf("\nHeap is full!!");
        return;
    }
    heap[++top].size = size;
    strcpy(heap[top].name, name);
}

void deleteBlock(char name[]) {
    int i;
    for (i = 0; i <= top; i++) {
        if (strcmp(heap[i].name, name) == 0) {
            heap[i].size = 0;
            break;
        }
    }
}

int main() {
    init();
    int choice, size;
    char name[20];

    do {
        printf("\n1. Add block");
        printf("\n2. Delete block");
        printf("\n3. Display heap");
        printf("\n4. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("\nEnter block name: ");
            scanf("%s", name);
            printf("\nEnter block size: ");
            scanf("%d", &size);
            addBlock(name, size);
            break;

        case 2:
            printf("\nEnter block name to delete: ");
            scanf("%s", name);
            deleteBlock(name);
            break;

        case 3:
            display();
            break;

        case 4:
            exit(0);

        default:
            printf("\nInvalid choice!!");
        }
    } while (choice!= 4);

    return 0;
}