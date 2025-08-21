//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <errno.h>

#define NUM_NODES 5
#define BUFFER_SIZE 256

typedef struct {
    int node_id;
    char message[BUFFER_SIZE];
} Node;

void* node_function(void* arg) {
    Node* node = (Node*)arg;

    // Simulate processing a message
    if (node->node_id % 2 == 0) {
        snprintf(node->message, BUFFER_SIZE, "Node %d: Processing even task.", node->node_id);
    } else {
        snprintf(node->message, BUFFER_SIZE, "Node %d: Processing odd task.", node->node_id);
    }

    // Simulating a communication error
    if (rand() % 5 == 0) {
        fprintf(stderr, "Node %d: Communication error occurred, terminating thread.\n", node->node_id);
        pthread_exit((void*)EXIT_FAILURE);
    }

    // Print result of processing
    printf("%s\n", node->message);
    
    pthread_exit((void*)EXIT_SUCCESS);
}

int main() {
    pthread_t threads[NUM_NODES];
    Node nodes[NUM_NODES];
    int ret;

    // Seed for random error simulation
    srand(time(NULL));

    for (int i = 0; i < NUM_NODES; i++) {
        nodes[i].node_id = i;
        ret = pthread_create(&threads[i], NULL, node_function, (void*)&nodes[i]);
        
        if (ret != 0) {
            fprintf(stderr, "Error creating thread for node %d: %s\n", i, strerror(ret));
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_NODES; i++) {
        void* status;
        ret = pthread_join(threads[i], &status);
        
        if (ret != 0) {
            fprintf(stderr, "Error joining thread for node %d: %s\n", i, strerror(ret));
            exit(EXIT_FAILURE);
        }

        if ((int)status == EXIT_FAILURE) {
            fprintf(stderr, "Node %d thread failed.\n", i);
        } else {
            printf("Node %d completed successfully.\n", i);
        }
    }

    printf("All nodes processing completed.\n");
    return EXIT_SUCCESS;
}