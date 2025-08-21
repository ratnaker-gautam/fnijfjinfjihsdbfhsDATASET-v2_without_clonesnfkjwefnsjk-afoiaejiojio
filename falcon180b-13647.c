//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    int candidate_index;
    time_t timestamp;
} vote_t;

candidate_t candidates[MAX_CANDIDATES];
vote_t votes[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Too many candidates.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_vote(int candidate_index) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Too many voters.\n");
        return;
    }
    votes[num_voters].candidate_index = candidate_index;
    votes[num_voters].timestamp = time(NULL);
    num_voters++;
}

void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");
    for (int i = 0; i < 100; i++) {
        add_vote(rand() % num_candidates);
    }
    print_results();
    return 0;
}