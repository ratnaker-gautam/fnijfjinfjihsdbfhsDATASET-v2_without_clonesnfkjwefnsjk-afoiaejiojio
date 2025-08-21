//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: decentralized
/*
 * Decentralized Database Simulation Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NODES 10

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int num_nodes;
} DecentralizedDatabase;

DecentralizedDatabase* create_database() {
    DecentralizedDatabase* db = (DecentralizedDatabase*)malloc(sizeof(DecentralizedDatabase));
    db->num_nodes = 0;
    return db;
}

void add_node(DecentralizedDatabase* db, char* key, char* value) {
    Node* node = &db->nodes[db->num_nodes++];
    strcpy(node->key, key);
    strcpy(node->value, value);
}

void update_node(DecentralizedDatabase* db, char* key, char* value) {
    for (int i = 0; i < db->num_nodes; i++) {
        if (strcmp(db->nodes[i].key, key) == 0) {
            strcpy(db->nodes[i].value, value);
            return;
        }
    }
}

char* query_node(DecentralizedDatabase* db, char* key) {
    for (int i = 0; i < db->num_nodes; i++) {
        if (strcmp(db->nodes[i].key, key) == 0) {
            return db->nodes[i].value;
        }
    }
    return NULL;
}

void delete_node(DecentralizedDatabase* db, char* key) {
    for (int i = 0; i < db->num_nodes; i++) {
        if (strcmp(db->nodes[i].key, key) == 0) {
            for (int j = i; j < db->num_nodes - 1; j++) {
                db->nodes[j] = db->nodes[j + 1];
            }
            db->num_nodes--;
            return;
        }
    }
}

int main() {
    DecentralizedDatabase* db = create_database();

    add_node(db, "name", "John Doe");
    add_node(db, "age", "25");
    add_node(db, "city", "New York");
    add_node(db, "country", "USA");

    printf("Querying node with key 'age': %s\n", query_node(db, "age"));

    update_node(db, "age", "30");
    printf("Querying node with key 'age' after update: %s\n", query_node(db, "age"));

    delete_node(db, "city");
    printf("Querying node with key 'city' after deletion: %s\n", query_node(db, "city"));

    return 0;
}