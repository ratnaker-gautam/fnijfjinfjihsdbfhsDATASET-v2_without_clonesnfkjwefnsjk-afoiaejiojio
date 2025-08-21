//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_NODES 3
#define MAX_USERS 5
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int id;
} User;

typedef struct {
    User users[MAX_USERS];
    int current_count;
    pthread_mutex_t lock;
} Node;

Node nodes[NUM_NODES];

void init_node(Node* node) {
    node->current_count = 0;
    pthread_mutex_init(&node->lock, NULL);
}

void add_user(Node* node, const char* name, int id) {
    pthread_mutex_lock(&node->lock);
    if (node->current_count < MAX_USERS) {
        strncpy(node->users[node->current_count].name, name, NAME_LENGTH);
        node->users[node->current_count].id = id;
        node->current_count++;
    } else {
        printf("Node is full. Cannot add user %s\n", name);
    }
    pthread_mutex_unlock(&node->lock);
}

User* get_user(Node* node, int id) {
    User* result = NULL;
    pthread_mutex_lock(&node->lock);
    for (int i = 0; i < node->current_count; i++) {
        if (node->users[i].id == id) {
            result = &node->users[i];
            break;
        }
    }
    pthread_mutex_unlock(&node->lock);
    return result;
}

void* node_operations(void* arg) {
    Node* node = (Node*)arg;

    add_user(node, "Alice", 1);
    add_user(node, "Bob", 2);
    add_user(node, "Charlie", 3);

    User* usr = get_user(node, 2);
    if (usr != NULL) {
        printf("Found user: %s with ID: %d in node.\n", usr->name, usr->id);
    } else {
        printf("User not found in node.\n");
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_NODES];

    for (int i = 0; i < NUM_NODES; i++) {
        init_node(&nodes[i]);
    }

    for (int i = 0; i < NUM_NODES; i++) {
        pthread_create(&threads[i], NULL, node_operations, (void*)&nodes[i]);
    }

    for (int i = 0; i < NUM_NODES; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Database simulation completed.\n");

    for (int i = 0; i < NUM_NODES; i++) {
        pthread_mutex_destroy(&nodes[i].lock);
    }

    return 0;
}