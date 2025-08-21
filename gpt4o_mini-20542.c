//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>

#define MAX_CANDIDATES 5
#define NUM_VOTERS 10

typedef struct {
    char name[50];
    int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];
pthread_mutex_t lock;

void* vote(void* arg) {
    int voter_id = *((int*) arg);
    int candidate_id = rand() % MAX_CANDIDATES; // Randomly select a candidate

    pthread_mutex_lock(&lock);
    candidates[candidate_id].votes++;
    pthread_mutex_unlock(&lock);

    printf("Voter %d voted for %s\n", voter_id, candidates[candidate_id].name);
    return NULL;
}

void initialize_candidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Eve");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void print_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    pthread_t threads[NUM_VOTERS];
    int voter_ids[NUM_VOTERS];
    int i;

    // Seed random number generator
    srand(time(NULL));
    
    initialize_candidates();
    
    // Initialize mutex
    if (pthread_mutex_init(&lock, NULL) != 0) {
        fprintf(stderr, "Mutex init has failed\n");
        return 1;
    }

    // Create voter threads
    for (i = 0; i < NUM_VOTERS; i++) {
        voter_ids[i] = i + 1; // Voter IDs from 1 to NUM_VOTERS
        pthread_create(&threads[i], NULL, vote, (void*)&voter_ids[i]);
    }

    // Wait for all threads to complete
    for (i = 0; i < NUM_VOTERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the final results
    print_results();

    // Destroy mutex
    pthread_mutex_destroy(&lock);
    
    return 0;
}