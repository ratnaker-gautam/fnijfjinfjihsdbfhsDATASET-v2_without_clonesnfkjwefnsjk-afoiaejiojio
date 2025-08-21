//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <time.h>

#define NUM_BAGGAGE_CLAIMS 5
#define NUM_BAGGAGE_HANDLERS 3
#define MAX_BAGGAGE 10

typedef struct {
    char id[20];
    int weight;
    int claim_number;
} Baggage;

Baggage baggage_queue[MAX_BAGGAGE];
int queue_size = 0;
pthread_mutex_t queue_lock;
pthread_cond_t queue_cond;

void *baggage_handler(void *arg) {
    while (1) {
        pthread_mutex_lock(&queue_lock);

        while (queue_size == 0) {
            pthread_cond_wait(&queue_cond, &queue_lock);
        }

        Baggage current_baggage = baggage_queue[--queue_size];
        printf("Handler %ld processing baggage: ID=%s, Weight=%d, Claim Number=%d\n", 
                (long)arg, current_baggage.id, current_baggage.weight, current_baggage.claim_number);
        
        pthread_mutex_unlock(&queue_lock);
        
        // Simulate processing time
        usleep(rand() % 2000000 + 1000000); // 1-3 seconds
        
        printf("Handler %ld completed baggage: ID=%s\n", (long)arg, current_baggage.id);
    }
    return NULL;
}

void produce_baggage(int claim_number) {
    Baggage new_baggage;
    snprintf(new_baggage.id, sizeof(new_baggage.id), "BAG-%d", rand() % 1000);
    new_baggage.weight = rand() % 50 + 1; // Random weight between 1 and 50
    new_baggage.claim_number = claim_number;

    pthread_mutex_lock(&queue_lock);
    
    if (queue_size < MAX_BAGGAGE) {
        baggage_queue[queue_size++] = new_baggage;
        printf("Produced baggage: ID=%s, Weight=%d, Claim Number=%d\n", 
                new_baggage.id, new_baggage.weight, new_baggage.claim_number);
        pthread_cond_signal(&queue_cond);
    } else {
        printf("Baggage queue full! Dropping baggage: ID=%s\n", new_baggage.id);
    }

    pthread_mutex_unlock(&queue_lock);
}

int main() {
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    srand(time(0));

    pthread_mutex_init(&queue_lock, NULL);
    pthread_cond_init(&queue_cond, NULL);

    // Create baggage handler threads
    for (long i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_create(&handlers[i], NULL, baggage_handler, (void *)i);
    }

    // Simulate baggage production
    for (int i = 1; i <= 20; i++) {
        for (int j = 0; j < NUM_BAGGAGE_CLAIMS; j++) {
            produce_baggage(j + 1);
            usleep(rand() % 500000 + 50000); // Simulates time between baggage arrivals
        }
    }

    // Let the handlers finish processing
    sleep(5);
    
    // Cleanup
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_cancel(handlers[i]);
    }

    pthread_mutex_destroy(&queue_lock);
    pthread_cond_destroy(&queue_cond);

    return 0;
}