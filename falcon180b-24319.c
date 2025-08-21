//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char *key;
    int value;
} hash_table_entry_t;

hash_table_entry_t hash_table[MAX_SIZE];

int hash_function(char *key) {
    int sum = 0;
    int i = 0;

    while (key[i]!= '\0') {
        sum += key[i];
        i++;
    }

    return sum % MAX_SIZE;
}

void insert(char *key, int value) {
    int index = hash_function(key);

    if (hash_table[index].key == NULL) {
        hash_table[index].key = strdup(key);
        hash_table[index].value = value;
    } else {
        printf("Key already exists in the table.\n");
    }
}

void search(char *key) {
    int index = hash_function(key);

    if (hash_table[index].key!= NULL) {
        printf("Key found with value %d.\n", hash_table[index].value);
    } else {
        printf("Key not found in the table.\n");
    }
}

void delete(char *key) {
    int index = hash_function(key);

    if (hash_table[index].key!= NULL) {
        free(hash_table[index].key);
        hash_table[index].key = NULL;
        hash_table[index].value = -1;
    } else {
        printf("Key not found in the table.\n");
    }
}

int main() {
    int choice;

    do {
        printf("Enter your choice:\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char key[100];
                int value;
                printf("Enter key: ");
                scanf("%s", key);
                printf("Enter value: ");
                scanf("%d", &value);
                insert(key, value);
                break;
            case 2:
                printf("Enter key to search: ");
                scanf("%s", key);
                search(key);
                break;
            case 3:
                printf("Enter key to delete: ");
                scanf("%s", key);
                delete(key);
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