//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_CREATURES 5
#define NUM_BERRIES 100

typedef struct {
    int id;
    int berries_collected;
} Creature;

pthread_mutex_t berry_mutex;  // Mutex for berry collection
int TotalBerriesGathered = 0;  // Total berries collected by all creatures

void* gather_berries(void* arg) {
    Creature* creature = (Creature*)arg;
    int berries = 0;

    while (berries < NUM_BERRIES / NUM_CREATURES) {
        usleep(rand() % 50000); // Simulate the time taken to gather berries

        pthread_mutex_lock(&berry_mutex);
        berries++;
        TotalBerriesGathered++;
        pthread_mutex_unlock(&berry_mutex);
    }

    creature->berries_collected = berries;
    return NULL;
}

void announce_totals(Creature creatures[]) {
    printf("Gathered Berries Report:\n");
    for (int i = 0; i < NUM_CREATURES; i++) {
        printf("Creature %d collected %d berries.\n", creatures[i].id, creatures[i].berries_collected);
    }
    printf("Total berries gathered by all creatures: %d\n", TotalBerriesGathered);
}

int main() {
    pthread_t threads[NUM_CREATURES];
    Creature creatures[NUM_CREATURES];

    srand(time(NULL)); // Seed the random number generator
    pthread_mutex_init(&berry_mutex, NULL); // Initialize the mutex

    // Create creatures and their respective threads
    for (int i = 0; i < NUM_CREATURES; i++) {
        creatures[i].id = i + 1;
        creatures[i].berries_collected = 0;
        pthread_create(&threads[i], NULL, gather_berries, (void*)&creatures[i]);
    }

    // Join all threads to ensure they complete before we proceed
    for (int i = 0; i < NUM_CREATURES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Announce the totals of berries collected
    announce_totals(creatures);

    pthread_mutex_destroy(&berry_mutex);  // Clean up the mutex
    return 0;
}