//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define TABLE_SIZE 101

typedef struct {
    char name[50];
    char description[100];
    time_t time;
} Entry;

typedef struct HashNode {
    Entry entry;
    struct HashNode *next;
} HashNode;

HashNode *table[TABLE_SIZE];

unsigned long hash(char *str) {
    unsigned long hash = 0;
    while (*str) {
        hash = ((hash << 5) + hash) + (*str++);
    }
    return hash % TABLE_SIZE;
}

void add_entry(char *name, char *description) {
    Entry new_entry = {0};
    strcpy(new_entry.name, name);
    strcpy(new_entry.description, description);
    time(&new_entry.time);

    unsigned long index = hash(name);
    HashNode *new_node = (HashNode *)calloc(1, sizeof(HashNode));
    new_node->entry = new_entry;

    if (table[index] == NULL) {
        table[index] = new_node;
    } else {
        HashNode *current = table[index];
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void view_entry(char *name) {
    unsigned long index = hash(name);
    HashNode *current = table[index];

    if (current == NULL) {
        printf("No entry found.\n");
        return;
    }

    while (strcmp(current->entry.name, name) != 0 && current->next != NULL) {
        current = current->next;
    }

    if (current->next != NULL) {
        printf("Multiple entries found.\n");
        return;
    }

    printf("Name: %s\n", current->entry.name);
    printf("Description: %s\n", current->entry.description);
    printf("Time: %s", ctime(&current->entry.time));
}

void delete_entry(char *name) {
    unsigned long index = hash(name);
    HashNode *current = table[index];
    HashNode *previous = NULL;

    if (current == NULL) {
        printf("No entry found.\n");
        return;
    }

    while (strcmp(current->entry.name, name) != 0 && current != NULL) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("No entry found.\n");
        return;
    }

    if (previous == NULL) {
        table[index] = current->next;
    } else {
        previous->next = current->next;
    }

    free(current);
}

int main() {
    add_entry("Test Entry 1", "This is a test entry 1.");
    add_entry("Test Entry 2", "This is a test entry 2.");

    view_entry("Test Entry 1");
    view_entry("Test Entry 2");
    view_entry("Test Entry 3"); // Should display "No entry found."

    delete_entry("Test Entry 1");

    view_entry("Test Entry 1"); // Should display "No entry found."
    view_entry("Test Entry 2");

    return 0;
}