//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 10

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int vote;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

pthread_mutex_t mtx;

void *voter(void *arg) {
    int i;
    voter_t *voter = (voter_t *) arg;

    for(i=0; i<MAX_CANDIDATES; i++) {
        pthread_mutex_lock(&mtx);
        if(candidates[i].votes < 0) {
            candidates[i].votes++;
            voter->vote = i+1;
        }
        pthread_mutex_unlock(&mtx);
    }

    return NULL;
}

int main() {
    int i, j;

    for(i=0; i<MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
        sprintf(candidates[i].name, "Candidate %d", i+1);
    }

    for(i=0; i<MAX_VOTERS; i++) {
        voters[i].vote = 0;
        sprintf(voters[i].name, "Voter %d", i+1);
    }

    pthread_t threads[MAX_VOTERS];

    for(i=0; i<MAX_VOTERS; i++) {
        pthread_create(&threads[i], NULL, voter, (void *)&voters[i]);
    }

    for(i=0; i<MAX_VOTERS; i++) {
        pthread_join(threads[i], NULL);
    }

    for(i=0; i<MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}