//Gemma-7B DATASET v1.0 Category: Database Indexing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ENTRIES 1024
#define MAX_KEY_LENGTH 256

struct entry {
    char key[MAX_KEY_LENGTH];
    struct entry* next;
};

struct index_node {
    struct entry* head;
    struct index_node* next;
};

struct index_tree {
    struct index_node* root;
};

void insert_entry(struct index_tree* tree, char* key)
{
    struct entry* new_entry = malloc(sizeof(struct entry));
    strcpy(new_entry->key, key);
    new_entry->next = NULL;

    if (tree->root == NULL) {
        tree->root = malloc(sizeof(struct index_node));
        tree->root->head = new_entry;
        tree->root->next = NULL;
    } else {
        struct index_node* current = tree->root;
        struct index_node* previous = NULL;

        while (current) {
            if (strcmp(key, current->head->key) < 0) {
                previous = current;
                current = current->next;
            } else {
                break;
            }
        }

        if (previous) {
            previous->next = malloc(sizeof(struct index_node));
            previous->next->head = new_entry;
            previous->next->next = NULL;
        } else {
            tree->root = malloc(sizeof(struct index_node));
            tree->root->head = new_entry;
            tree->root->next = NULL;
        }
    }
}

int main()
{
    struct index_tree* tree = malloc(sizeof(struct index_tree));
    tree->root = NULL;

    insert_entry(tree, "abc");
    insert_entry(tree, "bcd");
    insert_entry(tree, "cde");
    insert_entry(tree, "def");

    struct entry* entry = tree->root->head;

    while (entry) {
        printf("%s\n", entry->key);
        entry = entry->next;
    }

    return 0;
}