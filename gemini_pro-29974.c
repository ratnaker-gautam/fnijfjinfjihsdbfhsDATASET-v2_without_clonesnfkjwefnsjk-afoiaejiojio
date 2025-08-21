//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
// A mesmerizing simulation of airport baggage handling!

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

// Majestic baggage belt conveyor
sem_t belt;

// Luggage waiting to be loaded
pthread_mutex_t luggage_lock;
int luggage_count;

// Baggage handlers, ever so graceful
pthread_t handlers[5];

// Arrival of the next flight, a bustling affair
void flight_arrival() {
    pthread_mutex_lock(&luggage_lock);
    luggage_count += rand() % 100; // Unpredictable luggage galore!
    pthread_mutex_unlock(&luggage_lock);
    printf("Flight arrived, %d pieces of luggage to handle!\n", luggage_count);
}

// Baggage handler, the unsung heroes of the airport
void* baggage_handler(void* arg) {
    while (true) {
        // Wait for the luggage to grace the belt
        sem_wait(&belt);

        pthread_mutex_lock(&luggage_lock);
        if (luggage_count > 0) {
            luggage_count--;
            printf("Baggage handler %d: Gotcha! (%d left)\n", (int)arg, luggage_count);
        } else {
            printf("Baggage handler %d: Waiting for the next flight...\n", (int)arg);
        }
        pthread_mutex_unlock(&luggage_lock);
    }
}

int main() {
    // Initialize the grand baggage handling system
    sem_init(&belt, 0, 0);
    pthread_mutex_init(&luggage_lock, NULL);
    luggage_count = 0;

    // Summon the baggage handlers, their expertise unmatched
    for (int i = 0; i < 5; i++) {
        pthread_create(&handlers[i], NULL, baggage_handler, (void*)i);
    }

    // A symphony of flights, each bringing its luggagey charm
    for (int i = 0; i < 10; i++) {
        flight_arrival();
        sem_post(&belt); // The belt springs to life!
    }

    // A moment of respite, the airport catching its breath
    printf("All luggage handled, the airport sighs in relief\n");

    // Gracefully dismiss the baggage handlers, their duty fulfilled
    for (int i = 0; i < 5; i++) {
        pthread_join(handlers[i], NULL);
    }

    // The airport sleeps, dreaming of future luggage-filled adventures

    return 0;
}