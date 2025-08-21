//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

candidate_t candidates[NUM_CANDIDATES];
int num_candidates = 0;

void add_candidate(char* name) {
    if (num_candidates >= NUM_CANDIDATES) {
        printf("Error: Max number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void vote(int candidate_index) {
    if (candidate_index < 0 || candidate_index >= NUM_CANDIDATES) {
        printf("Error: Invalid candidate.\n");
        return;
    }

    candidates[candidate_index].votes++;
}

void print_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");
    add_candidate("David");
    add_candidate("Eve");

    int num_votes_cast = 0;
    while (num_votes_cast < NUM_VOTERS) {
        int candidate_index = rand() % NUM_CANDIDATES;
        vote(candidate_index);
        num_votes_cast++;
    }

    print_results();

    return 0;
}