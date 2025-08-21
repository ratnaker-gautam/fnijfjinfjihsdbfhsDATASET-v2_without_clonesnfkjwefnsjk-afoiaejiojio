//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_NUM_OF_CANDIDATES 10
#define MAX_NUM_OF_VOTERS 100
#define MAX_NUM_OF_VOTES 1000
#define MAX_NUM_OF_THREADS 10

typedef struct {
    char name[50];
    int id;
} Candidate;

typedef struct {
    int vote;
    int candidateId;
} Vote;

typedef struct {
    int numOfCandidates;
    int numOfVoters;
    int numOfVotes;
    Candidate candidates[MAX_NUM_OF_CANDIDATES];
    Vote votes[MAX_NUM_OF_VOTES];
} Election;

void *countVotes(void *param) {
    Election *election = (Election *) param;
    int i, j;
    int votesPerCandidate[MAX_NUM_OF_CANDIDATES] = {0};

    for (i = 0; i < election->numOfVotes; i++) {
        votesPerCandidate[election->votes[i].candidateId]++;
    }

    for (i = 0; i < election->numOfCandidates; i++) {
        printf("Candidate %s received %d votes\n", election->candidates[i].name, votesPerCandidate[i]);
    }

    return NULL;
}

int main() {
    Election election;
    int i, j;
    pthread_t threads[MAX_NUM_OF_THREADS];

    // Initialize election
    election.numOfCandidates = 0;
    election.numOfVoters = 0;
    election.numOfVotes = 0;

    // Add candidates
    strcpy(election.candidates[0].name, "Candidate 1");
    election.candidates[0].id = 1;
    strcpy(election.candidates[1].name, "Candidate 2");
    election.candidates[1].id = 2;
    strcpy(election.candidates[2].name, "Candidate 3");
    election.candidates[2].id = 3;
    election.numOfCandidates = 3;

    // Add voters
    for (i = 0; i < MAX_NUM_OF_VOTERS; i++) {
        strcpy(election.votes[i].candidateId, "1");
        election.votes[i].vote = 1;
        election.numOfVotes++;
    }

    // Create threads
    for (i = 0; i < MAX_NUM_OF_THREADS; i++) {
        pthread_create(&threads[i], NULL, countVotes, (void *)&election);
    }

    // Join threads
    for (i = 0; i < MAX_NUM_OF_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}