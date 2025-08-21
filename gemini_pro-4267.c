//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_BAGS 100
#define NUM_CHECKIN_COUNTERS 4
#define NUM_SECURITY_CHECKPOINTS 2
#define NUM_BAGGAGE_CLAIM_BELTS 3

// Semaphores to control access to shared resources
sem_t checkin_counters_semaphore;
sem_t security_checkpoints_semaphore;
sem_t baggage_claim_belts_semaphore;

// Mutex to protect shared data
pthread_mutex_t shared_data_mutex;

// Shared data
int num_bags_checked_in = 0;
int num_bags_passed_security = 0;
int num_bags_claimed = 0;

// Baggage struct
typedef struct baggage {
    int id;
    int weight;
    int destination;
} baggage;

// Function to simulate a passenger checking in their baggage
void *check_in(void *arg) {
    // Get the baggage ID
    int id = *(int *)arg;

    // Create a new baggage item
    baggage *bag = malloc(sizeof(baggage));
    bag->id = id;
    bag->weight = rand() % 50; // Random weight between 0 and 49 pounds
    bag->destination = rand() % 3; // Random destination between 0 and 2

    // Wait for a checkin counter to become available
    sem_wait(&checkin_counters_semaphore);

    // Check in the baggage
    printf("Passenger %d checked in baggage %d weighing %d pounds to destination %d.\n", id, bag->id, bag->weight, bag->destination);
    num_bags_checked_in++;

    // Release the checkin counter
    sem_post(&checkin_counters_semaphore);

    // Free the baggage item
    free(bag);

    return NULL;
}

// Function to simulate a baggage item passing through a security checkpoint
void *pass_security(void *arg) {
    // Get the baggage ID
    int id = *(int *)arg;

    // Wait for a security checkpoint to become available
    sem_wait(&security_checkpoints_semaphore);

    // Pass the baggage through security
    printf("Baggage %d passed through security.\n", id);
    num_bags_passed_security++;

    // Release the security checkpoint
    sem_post(&security_checkpoints_semaphore);

    return NULL;
}

// Function to simulate a passenger claiming their baggage
void *claim_baggage(void *arg) {
    // Get the baggage ID
    int id = *(int *)arg;

    // Wait for a baggage claim belt to become available
    sem_wait(&baggage_claim_belts_semaphore);

    // Claim the baggage
    printf("Passenger %d claimed baggage %d.\n", id, id);
    num_bags_claimed++;

    // Release the baggage claim belt
    sem_post(&baggage_claim_belts_semaphore);

    return NULL;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the semaphores
    sem_init(&checkin_counters_semaphore, 0, NUM_CHECKIN_COUNTERS);
    sem_init(&security_checkpoints_semaphore, 0, NUM_SECURITY_CHECKPOINTS);
    sem_init(&baggage_claim_belts_semaphore, 0, NUM_BAGGAGE_CLAIM_BELTS);

    // Initialize the mutex
    pthread_mutex_init(&shared_data_mutex, NULL);

    // Create the threads
    pthread_t checkin_threads[NUM_BAGS];
    pthread_t security_threads[NUM_BAGS];
    pthread_t claim_threads[NUM_BAGS];

    // Create the baggage IDs
    int baggage_ids[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        baggage_ids[i] = i;
    }

    // Start the threads
    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_create(&checkin_threads[i], NULL, check_in, (void *)&baggage_ids[i]);
        pthread_create(&security_threads[i], NULL, pass_security, (void *)&baggage_ids[i]);
        pthread_create(&claim_threads[i], NULL, claim_baggage, (void *)&baggage_ids[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_join(checkin_threads[i], NULL);
        pthread_join(security_threads[i], NULL);
        pthread_join(claim_threads[i], NULL);
    }

    // Destroy the semaphores
    sem_destroy(&checkin_counters_semaphore);
    sem_destroy(&security_checkpoints_semaphore);
    sem_destroy(&baggage_claim_belts_semaphore);

    // Destroy the mutex
    pthread_mutex_destroy(&shared_data_mutex);

    // Print the simulation results
    printf("Simulation complete.\n");
    printf("Total number of bags checked in: %d\n", num_bags_checked_in);
    printf("Total number of bags passed through security: %d\n", num_bags_passed_security);
    printf("Total number of bags claimed: %d\n", num_bags_claimed);

    return 0;
}