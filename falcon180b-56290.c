//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int voter_id;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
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

void add_voter(char* name, int voter_id) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voter_id = voter_id;
    num_voters++;
}

void vote(int voter_id, int candidate_index) {
    if (voter_id < 1 || voter_id > num_voters) {
        printf("Error: Invalid voter ID.\n");
        return;
    }
    if (candidate_index < 1 || candidate_index > num_candidates) {
        printf("Error: Invalid candidate index.\n");
        return;
    }
    candidates[candidate_index - 1].votes++;
}

void display_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Add candidates
    add_candidate("John Smith");
    add_candidate("Jane Doe");
    add_candidate("Bob Johnson");

    // Add voters
    add_voter("Alice", 1);
    add_voter("Bob", 2);
    add_voter("Charlie", 3);

    // Vote
    vote(1, 1);
    vote(2, 2);
    vote(3, 1);

    // Display results
    display_results();

    return 0;
}