//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define TABLE_SIZE 101

typedef struct Entry {
    char title[50];
    char content[200];
    time_t timestamp;
} Entry;

typedef struct HashNode {
    Entry entry;
    struct HashNode *next;
} HashNode;

HashNode *table[TABLE_SIZE];

void init_table() {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        table[i] = NULL;
    }
}

unsigned int hash(char *str) {
    unsigned int hash = 0;
    int c;

    while ((c = *str++)) {
        hash = (hash << 5) + hash + c;
        hash %= TABLE_SIZE;
    }

    return hash;
}

void add_entry(char *title, char *content) {
    Entry *new_entry = (Entry *) malloc(sizeof(Entry));
    strcpy(new_entry->title, title);
    strcpy(new_entry->content, content);
    new_entry->timestamp = time(NULL);

    HashNode *new_node = (HashNode *) malloc(sizeof(HashNode));
    new_node->entry = *new_entry;
    new_node->next = NULL;

    unsigned int index = hash(title);
    new_node->next = table[index];
    table[index] = new_node;
}

void view_entry(char *title) {
    unsigned int index = hash(title);
    HashNode *current = table[index];

    if (current == NULL) {
        printf("Entry not found.\n");
        return;
    }

    while (strcmp(current->entry.title, title) != 0) {
        current = current->next;

        if (current == NULL) {
            printf("Entry not found.\n");
            return;
        }
    }

    printf("Title: %s\n", current->entry.title);
    printf("Content: %s\n", current->entry.content);
    printf("Timestamp: %s", ctime(&current->entry.timestamp));
}

void delete_entry(char *title) {
    unsigned int index = hash(title);
    HashNode **current = &table[index];

    while (*current != NULL && strcmp((*current)->entry.title, title) != 0) {
        current = &((*current)->next);
    }

    if (*current == NULL) {
        printf("Entry not found.\n");
        return;
    }

    *current = (*current)->next;
    free((*current)->entry.title);
    free((*current)->entry.content);
    free(*current);
}

int main() {
    init_table();

    char command[20];
    char title[50], content[200];

    while (1) {
        printf("\nDigital Diary\n");
        printf("1. Add Entry\n");
        printf("2. View Entry\n");
        printf("3. Delete Entry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%s", command);

        if (strcmp(command, "1") == 0) {
            printf("Enter title: ");
            scanf("%s", title);
            printf("Enter content: ");
            scanf("%[^\n]s", content);

            add_entry(title, content);
            printf("Entry added successfully.\n");
        } else if (strcmp(command, "2") == 0) {
            printf("Enter title: ");
            scanf("%s", title);

            view_entry(title);
        } else if (strcmp(command, "3") == 0) {
            printf("Enter title: ");
            scanf("%s", title);

            delete_entry(title);
            printf("Entry deleted successfully.\n");
        } else if (strcmp(command, "4") == 0) {
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}