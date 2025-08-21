//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <stdbool.h>

typedef struct node {
    int data;
    struct node *next;
} node_t;

typedef struct queue {
    node_t *head;
    node_t *tail;
} queue_t;

void enqueue(queue_t *queue, int data) {
    node_t *new_node = (node_t *) malloc(sizeof(node_t));
    new_node->data = data;
    new_node->next = NULL;
    if (queue->tail == NULL) {
        queue->head = new_node;
        queue->tail = new_node;
    } else {
        queue->tail->next = new_node;
        queue->tail = new_node;
    }
}

int dequeue(queue_t *queue) {
    if (queue->head == NULL) {
        return -1;
    } else {
        int data = queue->head->data;
        node_t *temp = queue->head;
        queue->head = queue->head->next;
        free(temp);
        return data;
    }
}

int main() {
    srand(time(NULL));

    // Create the baggage queues
    queue_t baggage_queues[5];
    for (int i = 0; i < 5; i++) {
        baggage_queues[i].head = NULL;
        baggage_queues[i].tail = NULL;
    }

    // Generate random passenger arrivals
    int num_passengers = 100;
    int arrival_times[num_passengers];
    for (int i = 0; i < num_passengers; i++) {
        arrival_times[i] = rand() % 600;
    }

    // Simulate the baggage handling process
    int current_time = 0;
    while (current_time < 600) {
        // Process passenger arrivals
        for (int i = 0; i < num_passengers; i++) {
            if (arrival_times[i] == current_time) {
                // Add passenger's baggage to a random queue
                int queue_num = rand() % 5;
                enqueue(&baggage_queues[queue_num], i);
            }
        }

        // Process baggage handling
        for (int i = 0; i < 5; i++) {
            while (baggage_queues[i].head != NULL) {
                // Unload baggage from the queue
                int baggage_num = dequeue(&baggage_queues[i]);
                printf("Baggage %d unloaded at time %d\n", baggage_num, current_time);
            }
        }

        current_time++;
    }

    return 0;
}