//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_BAKERS 5
#define LOAVES_PER_BATCH 10

pthread_mutex_t oven_mutex;
int total_loaves_baked = 0;

void* baker(void* arg) {
    int baker_id = *(int*)arg;

    for (int i = 0; i < LOAVES_PER_BATCH; i++) {
        // Simulate time taken to bake a loaf
        sleep(rand() % 3 + 1); // Random sleep between 1 and 3 seconds

        // Lock the oven for safe updating
        pthread_mutex_lock(&oven_mutex);
        total_loaves_baked++;
        printf("Baker %d baked loaf %d\n", baker_id, total_loaves_baked);
        pthread_mutex_unlock(&oven_mutex);
    }

    printf("Baker %d has finished baking!\n", baker_id);
    return NULL;
}

int main() {
    pthread_t bakers[NUM_BAKERS];
    int baker_ids[NUM_BAKERS];
    
    // Initialize the mutex
    pthread_mutex_init(&oven_mutex, NULL);
    
    // Create threads for each baker
    for (int i = 0; i < NUM_BAKERS; i++) {
        baker_ids[i] = i + 1; // Baker IDs start from 1
        if (pthread_create(&bakers[i], NULL, baker, &baker_ids[i]) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Wait for all bakers to finish
    for (int i = 0; i < NUM_BAKERS; i++) {
        pthread_join(bakers[i], NULL);
    }

    printf("Total loaves baked: %d\n", total_loaves_baked);
    
    // Clean up the mutex
    pthread_mutex_destroy(&oven_mutex);
    
    return 0;
}