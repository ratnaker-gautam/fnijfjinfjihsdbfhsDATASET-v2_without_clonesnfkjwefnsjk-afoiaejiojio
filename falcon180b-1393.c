//Falcon-180B DATASET v1.0 Category: Memory management ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *key;
    int value;
    struct node *next;
} node;

node *hash_table[100];

int hash(char *key) {
    int sum = 0;
    while (*key) {
        sum += *key;
        key++;
    }
    return sum % 100;
}

void insert(char *key, int value) {
    int index = hash(key);
    node *new_node = (node *)malloc(sizeof(node));
    new_node->key = strdup(key);
    new_node->value = value;
    new_node->next = hash_table[index];
    hash_table[index] = new_node;
}

int search(char *key) {
    int index = hash(key);
    node *current = hash_table[index];
    while (current) {
        if (strcmp(current->key, key) == 0) {
            return current->value;
        }
        current = current->next;
    }
    return -1;
}

int main() {
    int choice, value;
    char key[50];

    for (int i = 0; i < 100; i++) {
        hash_table[i] = NULL;
    }

    while (1) {
        printf("1. Insert\n2. Search\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter key: ");
                scanf("%s", key);
                printf("Enter value: ");
                scanf("%d", &value);
                insert(key, value);
                break;
            case 2:
                printf("Enter key: ");
                scanf("%s", key);
                value = search(key);
                if (value == -1) {
                    printf("Key not found\n");
                } else {
                    printf("Value: %d\n", value);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}