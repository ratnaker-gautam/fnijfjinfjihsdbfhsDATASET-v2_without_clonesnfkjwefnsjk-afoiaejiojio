//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_BAGGAGE_HANDLERS 3

sem_t available_space;  // Semaphore for available slots in baggage claim
sem_t baggage_queue;    // Semaphore for baggage availability in queue

typedef struct {
    int id;             // Baggage ID
    int processing_time;// Processing time for each baggage
} Baggage;

Baggage baggage_queue_arr[MAX_BAGS];
int front = -1, rear = -1;

void enqueue(Baggage baggage) {
    if ((rear + 1) % MAX_BAGS == front) {
        printf("Baggage queue is full!\n");
        return;
    }
    rear = (rear + 1) % MAX_BAGS;
    baggage_queue_arr[rear] = baggage;
    if (front == -1) {
        front = 0;
    }
}

Baggage dequeue() {
    if (front == -1) {
        printf("Baggage queue is empty!\n");
        Baggage empty_baggage = {0, 0};
        return empty_baggage;
    }
    Baggage baggage = baggage_queue_arr[front];
    if (front == rear) {
        front = rear = -1; // Queue has now become empty after dequeue
    } else {
        front = (front + 1) % MAX_BAGS;
    }
    return baggage;
}

void* baggage_handler(void* arg) {
    int handler_id = *(int*)arg;
    while (1) {
        sem_wait(&baggage_queue);  // Wait for a baggage to process
        sem_wait(&available_space); // Wait if space is available for processing

        Baggage baggage = dequeue();
        printf("Handler %d processing baggage %d...\n", handler_id, baggage.id);
        sleep(baggage.processing_time); // Simulate processing time

        printf("Handler %d finished baggage %d\n", handler_id, baggage.id);
        sem_post(&available_space); // Release the space after processing
    }
}

void generate_baggage() {
    srand(time(NULL));
    for (int i = 0; i < MAX_BAGS; i++) {
        int processing_time = rand() % 4 + 1; // Random time between 1 and 4 seconds
        Baggage new_baggage = {i + 1, processing_time};
        printf("Generated baggage %d with processing time %d seconds\n", new_baggage.id, new_baggage.processing_time);
        enqueue(new_baggage);
        sem_post(&baggage_queue); // Signal that a new baggage is available
        sleep(1); // Simulate time taken to generate a new baggage
    }
}

int main() {
    sem_init(&available_space, 0, NUM_BAGGAGE_HANDLERS); // Initially all handlers are available
    sem_init(&baggage_queue, 0, 0);                      // Initially the baggage queue is empty

    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    int handler_ids[NUM_BAGGAGE_HANDLERS];

    // Create baggage handler threads
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggage_handler, (void*)&handler_ids[i]);
    }

    // Generate baggage
    generate_baggage();

    // Wait for threads to finish (should not happen in this infinite loop)
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    sem_destroy(&available_space);
    sem_destroy(&baggage_queue);
    
    return 0;
}