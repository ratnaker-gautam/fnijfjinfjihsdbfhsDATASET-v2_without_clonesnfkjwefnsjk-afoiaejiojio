//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
    int id;
    char *name;
    int votes;
} Candidate;

// Define the structure of a voter
typedef struct {
    int id;
    int candidate_id;
} Voter;

// Define the mutex lock for protecting the shared data
pthread_mutex_t lock;

// Define the condition variable for signaling when the voting is complete
pthread_cond_t cond;

// Define the array of candidates
Candidate candidates[MAX_CANDIDATES];

// Define the array of voters
Voter voters[MAX_VOTERS];

// Define the number of candidates and voters
int num_candidates;
int num_voters;

// Define the function for the voter thread
void *voter_thread(void *arg) {
    // Get the voter's id
    int id = *(int *)arg;

    // Acquire the mutex lock
    pthread_mutex_lock(&lock);

    // Wait for the voting to be complete
    pthread_cond_wait(&cond, &lock);

    // Release the mutex lock
    pthread_mutex_unlock(&lock);

    // Cast the voter's vote
    voters[id].candidate_id = rand() % num_candidates;

    return NULL;
}

// Define the function for the candidate thread
void *candidate_thread(void *arg) {
    // Get the candidate's id
    int id = *(int *)arg;

    // Acquire the mutex lock
    pthread_mutex_lock(&lock);

    // Initialize the candidate's votes to 0
    candidates[id].votes = 0;

    // Release the mutex lock
    pthread_mutex_unlock(&lock);

    // Wait for the voting to be complete
    pthread_cond_wait(&cond, &lock);

    // Acquire the mutex lock
    pthread_mutex_lock(&lock);

    // Count the candidate's votes
    for (int i = 0; i < num_voters; i++) {
        if (voters[i].candidate_id == id) {
            candidates[id].votes++;
        }
    }

    // Release the mutex lock
    pthread_mutex_unlock(&lock);

    return NULL;
}

// Define the main function
int main() {
    // Initialize the mutex lock and condition variable
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond, NULL);

    // Initialize the array of candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].id = i;
        candidates[i].name = NULL;
        candidates[i].votes = 0;
    }

    // Initialize the array of voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].id = i;
        voters[i].candidate_id = -1;
    }

    // Get the number of candidates and voters
    printf("Enter the number of candidates: ");
    scanf("%d", &num_candidates);

    printf("Enter the number of voters: ");
    scanf("%d", &num_voters);

    // Create the voter threads
    pthread_t voter_threads[MAX_VOTERS];
    for (int i = 0; i < num_voters; i++) {
        pthread_create(&voter_threads[i], NULL, voter_thread, (void *)&i);
    }

    // Create the candidate threads
    pthread_t candidate_threads[MAX_CANDIDATES];
    for (int i = 0; i < num_candidates; i++) {
        pthread_create(&candidate_threads[i], NULL, candidate_thread, (void *)&i);
    }

    // Join the voter threads
    for (int i = 0; i < num_voters; i++) {
        pthread_join(voter_threads[i], NULL);
    }

    // Join the candidate threads
    for (int i = 0; i < num_candidates; i++) {
        pthread_join(candidate_threads[i], NULL);
    }

    // Print the results of the election
    printf("The results of the election are:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("Candidate %d: %s - %d votes\n", candidates[i].id, candidates[i].name, candidates[i].votes);
    }

    // Destroy the mutex lock and condition variable
    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);

    return 0;
}