//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define MAX_NUM_KEYS 1000

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} KeyValue;

int num_keys = 0;
KeyValue keys[MAX_NUM_KEYS];

void insert_key(char* key, char* value) {
    if (num_keys >= MAX_NUM_KEYS) {
        printf("Error: Maximum number of keys reached.\n");
        return;
    }
    strcpy(keys[num_keys].key, key);
    strcpy(keys[num_keys].value, value);
    num_keys++;
}

void delete_key(char* key) {
    int i;
    for (i = 0; i < num_keys; i++) {
        if (strcmp(keys[i].key, key) == 0) {
            memmove(&keys[i], &keys[i + 1], (num_keys - i - 1) * sizeof(KeyValue));
            num_keys--;
            return;
        }
    }
    printf("Error: Key not found.\n");
}

void search_key(char* key) {
    int i;
    for (i = 0; i < num_keys; i++) {
        if (strcmp(keys[i].key, key) == 0) {
            printf("Value: %s\n", keys[i].value);
            return;
        }
    }
    printf("Error: Key not found.\n");
}

int main() {
    int choice, i;
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];

    for (i = 0; i < MAX_NUM_KEYS; i++) {
        keys[i].key[0] = '\0';
        keys[i].value[0] = '\0';
    }

    while (1) {
        printf("1. Insert key\n2. Delete key\n3. Search key\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter key: ");
            scanf("%s", key);
            printf("Enter value: ");
            scanf("%s", value);
            insert_key(key, value);
            break;
        case 2:
            printf("Enter key: ");
            scanf("%s", key);
            delete_key(key);
            break;
        case 3:
            printf("Enter key: ");
            scanf("%s", key);
            search_key(key);
            break;
        case 4:
            exit(0);
        default:
            printf("Error: Invalid choice.\n");
        }
    }

    return 0;
}