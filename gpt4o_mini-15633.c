//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_RECORDS 100
#define MAX_NODES 3
#define MAX_INDEX_LENGTH 50

typedef struct Record {
    int id;
    char data[100];
} Record;

typedef struct Node {
    Record records[MAX_RECORDS];
    int record_count;
    char index[MAX_INDEX_LENGTH];
    pthread_mutex_t lock;
} Node;

Node nodes[MAX_NODES];

// Function to add a record to a specific node
void add_record(Node *node, int id, const char *data) {
    pthread_mutex_lock(&node->lock);
    if (node->record_count < MAX_RECORDS) {
        node->records[node->record_count].id = id;
        strcpy(node->records[node->record_count].data, data);
        node->record_count++;
        printf("Record added to Node [%s]: {%d, %s}\n", node->index, id, data);
    } else {
        printf("Node [%s] is full!\n", node->index);
    }
    pthread_mutex_unlock(&node->lock);
}

// Function to create an index for a node
void create_index(Node *node) {
    snprintf(node->index, MAX_INDEX_LENGTH, "Node-%d", (int)(node - nodes));
}

// Function to display records for a specific node
void display_records(Node *node) {
    pthread_mutex_lock(&node->lock);
    printf("Records in Node [%s]:\n", node->index);
    for (int i = 0; i < node->record_count; i++) {
        printf("ID: %d, Data: %s\n", node->records[i].id, node->records[i].data);
    }
    pthread_mutex_unlock(&node->lock);
}

// Function to search for a record by ID in all nodes
void search_record(int id) {
    for (int i = 0; i < MAX_NODES; i++) {
        Node *node = &nodes[i];
        pthread_mutex_lock(&node->lock);
        for (int j = 0; j < node->record_count; j++) {
            if (node->records[j].id == id) {
                printf("Record found in Node [%s]: {%d, %s}\n", node->index, id, node->records[j].data);
                pthread_mutex_unlock(&node->lock);
                return;
            }
        }
        pthread_mutex_unlock(&node->lock);
    }
    printf("Record with ID %d not found in any node.\n", id);
}

// Thread function to simulate adding records into nodes
void* node_function(void* arg) {
    Node *node = (Node *)arg;
    const char *data_samples[] = {"Data1", "Data2", "Data3", "Data4", "Data5"};

    for (int i = 0; i < 5; i++) {
        add_record(node, i + (node - nodes) * 5, data_samples[i]);
        sleep(1); // Simulating some delay
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_NODES];

    // Initialize nodes and their locks
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].record_count = 0;
        create_index(&nodes[i]);
        pthread_mutex_init(&nodes[i].lock, NULL);
    }

    // Create threads for each node to add records
    for (int i = 0; i < MAX_NODES; i++) {
        pthread_create(&threads[i], NULL, node_function, &nodes[i]);
    }

    // Wait for threads to finish
    for (int i = 0; i < MAX_NODES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Display records of each node
    for (int i = 0; i < MAX_NODES; i++) {
        display_records(&nodes[i]);
    }

    // Search for a specific record ID
    search_record(2); // Change ID here to test different searches

    // Clean up
    for (int i = 0; i < MAX_NODES; i++) {
        pthread_mutex_destroy(&nodes[i].lock);
    }

    return 0;
}