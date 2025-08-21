//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <math.h>

#define NUM_THREADS 10
#define NUM_ELECTIONS 5
#define NUM_CANDIDATES 3

// Global variables
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
int total_votes[NUM_ELECTIONS][NUM_CANDIDATES];
int num_threads;

// Thread function
void* vote(void* arg) {
    int election = (int)arg;
    int candidate = (int)rand() % NUM_CANDIDATES;
    int index = (int)arg;
    pthread_mutex_lock(&lock);
    total_votes[election][candidate]++;
    printf("Thread %d voted for candidate %d in election %d\n", index, candidate, election);
    pthread_mutex_unlock(&lock);
    pthread_exit(NULL);
}

// Main function
int main() {
    srand(time(NULL));
    num_threads = NUM_THREADS;
    pthread_t threads[num_threads];
    int election_id;
    int candidate_id;
    int index;

    // Create threads and start voting
    for (int i = 0; i < num_threads; i++) {
        election_id = (int)rand() % NUM_ELECTIONS;
        candidate_id = (int)rand() % NUM_CANDIDATES;
        index = i;
        pthread_create(&threads[i], NULL, vote, (void*)election_id);
    }

    // Wait for all threads to finish
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    for (int i = 0; i < NUM_ELECTIONS; i++) {
        for (int j = 0; j < NUM_CANDIDATES; j++) {
            printf("%d votes for candidate %d in election %d\n", total_votes[i][j], j, i);
        }
    }

    return 0;
}