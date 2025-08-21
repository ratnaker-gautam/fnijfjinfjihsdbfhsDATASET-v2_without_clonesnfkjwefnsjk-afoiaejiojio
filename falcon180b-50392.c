//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 100

typedef struct {
    int data;
    bool is_deleted;
} Node;

void create(Node *arr) {
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i].data = -1;
        arr[i].is_deleted = false;
    }
}

void insert(Node *arr, int key) {
    int i = 0;
    while (arr[i].data!= key && i < MAX_SIZE - 1) {
        i++;
    }
    if (arr[i].data == key) {
        printf("Key already exists.\n");
    } else {
        arr[i].data = key;
        arr[i].is_deleted = false;
        printf("Key inserted successfully.\n");
    }
}

void delete(Node *arr, int key) {
    int i = 0;
    while (arr[i].data!= key && i < MAX_SIZE - 1) {
        i++;
    }
    if (arr[i].data == key) {
        arr[i].is_deleted = true;
        printf("Key deleted successfully.\n");
    } else {
        printf("Key not found.\n");
    }
}

void search(Node *arr, int key) {
    int i = 0;
    while (arr[i].data!= key && i < MAX_SIZE - 1) {
        i++;
    }
    if (arr[i].data == key) {
        printf("Key found at position %d.\n", i);
    } else {
        printf("Key not found.\n");
    }
}

int main() {
    Node arr[MAX_SIZE];
    create(arr);
    int choice, key;
    do {
        printf("1. Insert\n2. Delete\n3. Search\n4. Exit\nEnter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter key: ");
                scanf("%d", &key);
                insert(arr, key);
                break;
            case 2:
                printf("Enter key: ");
                scanf("%d", &key);
                delete(arr, key);
                break;
            case 3:
                printf("Enter key: ");
                scanf("%d", &key);
                search(arr, key);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);
    return 0;
}