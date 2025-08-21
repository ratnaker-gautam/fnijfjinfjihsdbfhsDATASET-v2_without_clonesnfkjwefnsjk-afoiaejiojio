//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
} Record;

typedef struct {
    Record records[MAX_ENTRIES];
    int count;
} Database;

typedef struct Node {
    int id;
    struct Node* left;
    struct Node* right;
} IndexNode;

Database db;
IndexNode* root = NULL;

void init_database() {
    db.count = 0;
}

void add_record(int id, const char* name) {
    if (db.count >= MAX_ENTRIES) {
        printf("Database is full!\n");
        return;
    }
    
    db.records[db.count].id = id;
    strncpy(db.records[db.count].name, name, NAME_LENGTH);
    db.count++;
}

void print_database() {
    printf("\nDatabase Records:\n");
    for (int i = 0; i < db.count; i++) {
        printf("ID: %d, Name: %s\n", db.records[i].id, db.records[i].name);
    }
}

IndexNode* create_index_node(int id) {
    IndexNode* newNode = (IndexNode*)malloc(sizeof(IndexNode));
    newNode->id = id;
    newNode->left = newNode->right = NULL;
    return newNode;
}

void insert_index(IndexNode** node, int id) {
    if (*node == NULL) {
        *node = create_index_node(id);
        return;
    }

    if (id < (*node)->id) {
        insert_index(&(*node)->left, id);
    } else {
        insert_index(&(*node)->right, id);
    }
}

IndexNode* search_index(IndexNode* node, int id) {
    if (node == NULL || node->id == id) {
        return node;
    } 
    
    if (id < node->id) {
        return search_index(node->left, id);
    }

    return search_index(node->right, id);
}

void free_index(IndexNode* node) {
    if (node != NULL) {
        free_index(node->left);
        free_index(node->right);
        free(node);
    }
}

void search_record(int id) {
    IndexNode* result = search_index(root, id);
    if (result != NULL) {
        for (int i = 0; i < db.count; i++) {
            if (db.records[i].id == id) {
                printf("Record Found: ID: %d, Name: %s\n", id, db.records[i].name);
                return;
            }
        }
    }
    printf("Record with ID %d not found.\n", id);
}

void index_records() {
    for (int i = 0; i < db.count; i++) {
        insert_index(&root, db.records[i].id);
    }
}

void display_index(IndexNode* node) {
    if (node != NULL) {
        display_index(node->left);
        printf("Index ID: %d\n", node->id);
        display_index(node->right);
    }
}

int main() {
    init_database();
    
    add_record(101, "Alice");
    add_record(102, "Bob");
    add_record(103, "Charlie");
    
    print_database();
    
    index_records();
    printf("\nIndex of Records:\n");
    display_index(root);
    
    int searchId;
    printf("\nEnter ID to search for: ");
    scanf("%d", &searchId);
    search_record(searchId);
    
    free_index(root);
    return 0;
}