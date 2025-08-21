//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAKERS 5
#define NUM_PASTRIES 10

pthread_mutex_t mutex;
pthread_cond_t cond;
int pastries_ready = 0;

// Function to simulate the time taken to prepare a pastry based on skill level
void bake_pasty(int baker_id, int skill_level) {
    printf("Baker %d is preparing a pastry with skill level %d...\n", baker_id, skill_level);
    int bake_time = (rand() % 3 + 1) * (10 - skill_level); // Decreases bake time with skill
    sleep(bake_time);
    printf("Baker %d has finished a pastry!\n", baker_id);
}

// The function for each baker thread
void *baker(void *arg) {
    int baker_id = *(int *)arg;
    int skill_level = rand() % 5 + 1; // Skill level from 1 to 5

    for (int i = 0; i < NUM_PASTRIES / NUM_BAKERS; i++) {
        bake_pasty(baker_id, skill_level);
        
        // Lock the mutex before updating the shared pastries_ready
        pthread_mutex_lock(&mutex);
        pastries_ready++;
        printf("Total pastries ready: %d\n", pastries_ready);
        pthread_cond_signal(&cond); // Signal the main thread that a pastry is ready
        pthread_mutex_unlock(&mutex);
    }
    
    return NULL;
}

int main() {
    srand(time(0)); // Seed for random number generation
    pthread_t bakers[NUM_BAKERS];
    int baker_ids[NUM_BAKERS];

    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create baker threads
    for (int i = 0; i < NUM_BAKERS; i++) {
        baker_ids[i] = i + 1; // Assign unique baker ID
        pthread_create(&bakers[i], NULL, baker, &baker_ids[i]);
    }

    // Main thread waiting for all pastries to be ready
    for (int i = 0; i < NUM_PASTRIES; i++) {
        pthread_mutex_lock(&mutex);
        while (pastries_ready <= i) { // Wait until a pastry is ready
            pthread_cond_wait(&cond, &mutex);
        }
        pthread_mutex_unlock(&mutex);
    }

    // Cleanup: Joining threads, destroying mutex and condition variable
    for (int i = 0; i < NUM_BAKERS; i++) {
        pthread_join(bakers[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    printf("All pastries have been baked! Total: %d\n", pastries_ready);
    return 0;
}