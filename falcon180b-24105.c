//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[100];
    int votes;
} candidate_t;

typedef struct {
    int voter_id;
    int selected_candidate;
} vote_t;

candidate_t candidates[MAX_CANDIDATES];
vote_t votes[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(int voter_id, int selected_candidate) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    votes[num_voters].voter_id = voter_id;
    votes[num_voters].selected_candidate = selected_candidate;
    num_voters++;
}

void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s (%d votes)\n", i+1, candidates[i].name, candidates[i].votes);
    }
}

void print_results() {
    printf("\nResults:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter(1, 1);
    add_voter(2, 2);
    add_voter(3, 1);

    print_candidates();

    for (int i = 0; i < num_voters; i++) {
        int selected_candidate = votes[i].selected_candidate;
        candidates[selected_candidate-1].votes++;
    }

    print_results();

    return 0;
}