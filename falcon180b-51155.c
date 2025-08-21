//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 10
#define MAX_VOTES_PER_CANDIDATE 100

typedef struct {
    int candidate_id;
    int vote_count;
} Candidate;

typedef struct {
    int candidate_id;
    int vote_count;
    pthread_mutex_t mutex;
} Voter;

Candidate candidates[NUM_CANDIDATES];
Voter voters[NUM_VOTERS];

void init_candidates() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        candidates[i].candidate_id = i + 1;
        candidates[i].vote_count = 0;
    }
}

void init_voters() {
    for (int i = 0; i < NUM_VOTERS; i++) {
        voters[i].candidate_id = 0;
        voters[i].vote_count = 0;
        pthread_mutex_init(&voters[i].mutex, NULL);
    }
}

void *voter_thread(void *param) {
    int voter_id = *(int *) param;
    int candidate_id = rand() % NUM_CANDIDATES + 1;

    pthread_mutex_lock(&voters[voter_id].mutex);
    voters[voter_id].candidate_id = candidate_id;
    pthread_mutex_unlock(&voters[voter_id].mutex);

    sleep(1);

    pthread_mutex_lock(&voters[voter_id].mutex);
    candidates[candidate_id - 1].vote_count++;
    voters[voter_id].vote_count++;
    pthread_mutex_unlock(&voters[voter_id].mutex);

    return NULL;
}

int main() {
    srand(time(NULL));

    init_candidates();
    init_voters();

    pthread_t threads[NUM_VOTERS];

    for (int i = 0; i < NUM_VOTERS; i++) {
        pthread_create(&threads[i], NULL, voter_thread, (void *) &i);
    }

    for (int i = 0; i < NUM_VOTERS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("Candidate %d: %d votes\n", candidates[i].candidate_id, candidates[i].vote_count);
    }

    return 0;
}