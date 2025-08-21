//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define NUM_TRAVELERS 5
#define BUFFER_SIZE 256

char *time_periods[] = {
    "The Jurassic Period",
    "Ancient Egypt",
    "The Middle Ages",
    "The Roaring Twenties",
    "The Future (Year 3000)"
};

void *time_travel(void *arg) {
    int traveler_id = *((int *)arg);
    int time_period_index = rand() % (sizeof(time_periods) / sizeof(time_periods[0]));
    const char *time_period = time_periods[time_period_index];

    printf("Traveler %d is traveling to %s...\n", traveler_id, time_period);
    sleep(rand() % 3 + 1); // Simulate time travel duration
    printf("Traveler %d has arrived in %s!\n", traveler_id, time_period);

    // Simulate experiences in the chosen time period
    char experience[BUFFER_SIZE];
    snprintf(experience, BUFFER_SIZE, "Traveler %d's experience in %s: Felt the ancient thrill!\n", traveler_id, time_period);
    
    // Print experience
    printf("%s", experience);

    return NULL;
}

int main() {
    pthread_t travelers[NUM_TRAVELERS];
    int traveler_ids[NUM_TRAVELERS];

    srand(time(NULL)); // Seed for random time travel selection

    // Create threads for each traveler
    for (int i = 0; i < NUM_TRAVELERS; i++) {
        traveler_ids[i] = i + 1; // Traveler IDs start from 1
        if (pthread_create(&travelers[i], NULL, time_travel, &traveler_ids[i])) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    // Join all threads
    for (int i = 0; i < NUM_TRAVELERS; i++) {
        if (pthread_join(travelers[i], NULL)) {
            fprintf(stderr, "Error joining thread\n");
            return 2;
        }
    }

    printf("All travelers have returned from their time journeys!\n");
    return 0;
}