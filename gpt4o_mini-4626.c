//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
#include <pthread.h>

#define NUM_NODES 5
#define INPUT_SIZE 256
#define HASH_SIZE SHA256_DIGEST_LENGTH

typedef struct {
    char input[INPUT_SIZE];
    unsigned char hash[HASH_SIZE];
} NodeData;

void* compute_hash(void* arg) {
    NodeData* nodeData = (NodeData*) arg;
    SHA256((unsigned char*) nodeData->input, strlen(nodeData->input), nodeData->hash);
    return NULL;
}

void print_hash(unsigned char* hash) {
    for(int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash[i]);
    }
    printf("\n");
}

int main() {
    pthread_t threads[NUM_NODES];
    NodeData nodes[NUM_NODES];
    
    // Sample input data to hash
    const char* inputData[NUM_NODES] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with one step.",
        "To be or not to be, that is the question.",
        "All that glitters is not gold.",
        "In the middle of difficulty lies opportunity."
    };

    // Initialize node data
    for(int i = 0; i < NUM_NODES; i++) {
        strcpy(nodes[i].input, inputData[i]);
    }
    
    // Create threads for each node to compute the hash
    for(int i = 0; i < NUM_NODES; i++) {
        pthread_create(&threads[i], NULL, compute_hash, (void*) &nodes[i]);
    }
    
    // Wait for all threads to complete
    for(int i = 0; i < NUM_NODES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the results from each node
    printf("Computed hash values:\n");
    for(int i = 0; i < NUM_NODES; i++) {
        printf("Node %d Input: %s\n", i+1, nodes[i].input);
        printf("Node %d Hash:  ", i+1);
        print_hash(nodes[i].hash);
    }

    return 0;
}