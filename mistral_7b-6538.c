//MISTRAL-7B DATASET v1.0 Category: Database Indexing System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101
#define KEY_LENGTH 20
#define RECORD_SIZE 50

typedef struct {
    char key[KEY_LENGTH];
    char data[RECORD_SIZE];
} Record;

typedef struct HashNode {
    Record record;
    struct HashNode *next;
} HashNode;

HashNode *hash_table[TABLE_SIZE];

int hash_func(char *key) {
    int hash = 0;
    for (int i = 0; i < KEY_LENGTH; i++) {
        hash += tolower(key[i]) * (i + 1);
    }
    return hash % TABLE_SIZE;
}

void create_database() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        hash_table[i] = NULL;
    }
}

void insert_record(char *key, char *data) {
    int index = hash_func(key);
    HashNode *new_node = (HashNode *) malloc(sizeof(HashNode));
    strcpy(new_node->record.key, key);
    strcpy(new_node->record.data, data);
    new_node->next = hash_table[index];
    hash_table[index] = new_node;
}

HashNode *search_record(char *key) {
    int index = hash_func(key);
    HashNode *current = hash_table[index];
    while (current != NULL) {
        if (strcmp(current->record.key, key) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void print_record(Record record) {
    printf("Key: %s\n", record.key);
    printf("Data: %s\n", record.data);
}

int main() {
    create_database();

    char command[50];
    char key[KEY_LENGTH];
    char data[RECORD_SIZE];

    while (1) {
        printf("> ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "insert") == 0) {
            printf("Enter key: ");
            scanf("%s", key);
            printf("Enter data: ");
            scanf("%s", data);
            insert_record(key, data);
            printf("Record inserted.\n");
        } else if (strcmp(command, "search") == 0) {
            printf("Enter key: ");
            scanf("%s", key);
            HashNode *found = search_record(key);
            if (found != NULL) {
                printf("Record found:\n");
                print_record(found->record);
            } else {
                printf("Record not found.\n");
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}