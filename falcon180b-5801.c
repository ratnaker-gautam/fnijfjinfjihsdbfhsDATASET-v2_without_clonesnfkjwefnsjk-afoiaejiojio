//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_KEY_SIZE 100
#define MAX_VALUE_SIZE 1000
#define HASH_TABLE_SIZE 100

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Entry;

Entry table[HASH_TABLE_SIZE];

int hash_function(char* key) {
    int hash = 0;
    for (int i = 0; i < strlen(key); i++) {
        hash += tolower(key[i]);
    }
    return hash % HASH_TABLE_SIZE;
}

void insert_entry(char* key, char* value) {
    int index = hash_function(key);
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (strcmp(table[i].key, key) == 0) {
            strcpy(table[i].value, value);
            return;
        }
    }
    strcpy(table[index].key, key);
    strcpy(table[index].value, value);
}

void remove_entry(char* key) {
    int index = hash_function(key);
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (strcmp(table[i].key, key) == 0) {
            strcpy(table[i].key, "");
            strcpy(table[i].value, "");
            return;
        }
    }
}

void search_entry(char* key) {
    int index = hash_function(key);
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        if (strcmp(table[i].key, key) == 0) {
            printf("Key: %s\nValue: %s\n", table[i].key, table[i].value);
            return;
        }
    }
    printf("Key not found.\n");
}

int main() {
    char choice;
    do {
        printf("1. Insert entry\n2. Remove entry\n3. Search entry\n4. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char key[MAX_KEY_SIZE];
                char value[MAX_VALUE_SIZE];
                printf("Enter key: ");
                scanf("%s", key);
                printf("Enter value: ");
                scanf("%s", value);
                insert_entry(key, value);
                break;
            case '2':
                char remove_key[MAX_KEY_SIZE];
                printf("Enter key to remove: ");
                scanf("%s", remove_key);
                remove_entry(remove_key);
                break;
            case '3':
                char search_key[MAX_KEY_SIZE];
                printf("Enter key to search: ");
                scanf("%s", search_key);
                search_entry(search_key);
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= '4');
    return 0;
}