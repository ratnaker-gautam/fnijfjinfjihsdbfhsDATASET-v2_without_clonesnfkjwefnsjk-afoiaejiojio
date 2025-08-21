//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate_t;

candidate_t candidates[MAX_CANDIDATES];
int num_candidates = 0;

void add_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void vote(int voter_id, int candidate_id) {
    if (voter_id >= MAX_VOTERS || candidate_id >= num_candidates) {
        printf("Error: invalid voter or candidate ID.\n");
        return;
    }

    candidates[candidate_id].votes++;
}

void display_results() {
    printf("\nElection Results:\n");
    printf("==================\n");

    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s - %d votes\n", i + 1, candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("John Doe");
    add_candidate("Jane Smith");
    add_candidate("Bob Johnson");

    vote(1, 0);
    vote(2, 1);
    vote(3, 0);
    vote(4, 0);
    vote(5, 1);
    vote(6, 2);

    display_results();

    return 0;
}