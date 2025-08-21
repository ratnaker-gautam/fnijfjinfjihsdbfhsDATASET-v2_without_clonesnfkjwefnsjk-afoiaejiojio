//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define NODE_COUNT 5
#define TRANSACTIONS_PER_NODE 10
#define MAX_DATA_SIZE 100

typedef struct {
    int id;
    int transactions[TRANSACTIONS_PER_NODE];
    int transaction_count;
} Node;

Node nodes[NODE_COUNT];

void* mine_data(void* arg) {
    Node* node = (Node*)arg;
    srand(time(NULL) + node->id); // Seed random number generator for each thread

    // Simulate collection of transactions
    for (int i = 0; i < TRANSACTIONS_PER_NODE; i++) {
        node->transactions[i] = rand() % 100; // Random number between 0 and 99
    }
    
    // Count the number of transactions
    node->transaction_count = TRANSACTIONS_PER_NODE;
    printf("Node %d mined %d transactions.\n", node->id, node->transaction_count);
    
    pthread_exit(NULL);
}

void aggregate_data() {
    int total_transactions = 0;
    int sum = 0;
    
    for (int i = 0; i < NODE_COUNT; i++) {
        total_transactions += nodes[i].transaction_count;
        for (int j = 0; j < nodes[i].transaction_count; j++) {
            sum += nodes[i].transactions[j];
        }
    }
    
    printf("\nAggregate Data:\n");
    printf("Total Transactions: %d\n", total_transactions);
    printf("Average Transaction Value: %.2f\n", (total_transactions > 0) ? (double)sum / total_transactions : 0);
}

int main() {
    pthread_t threads[NODE_COUNT];

    // Initialize nodes
    for (int i = 0; i < NODE_COUNT; i++) {
        nodes[i].id = i;
        nodes[i].transaction_count = 0;
    }

    // Create threads for decentralized mining
    for (int i = 0; i < NODE_COUNT; i++) {
        if (pthread_create(&threads[i], NULL, mine_data, (void*)&nodes[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NODE_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    // Aggregate the mined data from all nodes
    aggregate_data();

    return 0;
}