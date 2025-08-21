//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Entry;

Entry database[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* key, char* value) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Database is full!\n");
        exit(1);
    }
    strcpy(database[num_entries].key, key);
    strcpy(database[num_entries].value, value);
    num_entries++;
}

void search_entry(char* key) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(database[i].key, key) == 0) {
            printf("Value: %s\n", database[i].value);
            return;
        }
    }
    printf("Entry not found!\n");
}

int main() {
    char choice;
    while (1) {
        printf("1. Add entry\n2. Search entry\n3. Exit\n");
        scanf("%c", &choice);
        switch (choice) {
            case '1':
                char key[MAX_KEY_LENGTH];
                char value[MAX_VALUE_LENGTH];
                printf("Enter key: ");
                scanf("%s", key);
                printf("Enter value: ");
                scanf("%s", value);
                add_entry(key, value);
                break;
            case '2':
                char search_key[MAX_KEY_LENGTH];
                printf("Enter key to search: ");
                scanf("%s", search_key);
                search_entry(search_key);
                break;
            case '3':
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}