//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate_t;

candidate_t candidates[MAX_CANDIDATES];
int num_candidates = 0;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int voter_id;
    int voted;
} voter_t;

voter_t voters[MAX_VOTERS];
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

void add_voter(char* name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Too many voters.\n");
        return;
    }

    strcpy(voters[num_voters].name, name);
    voters[num_voters].voter_id = num_voters + 1;
    voters[num_voters].voted = 0;
    num_voters++;
}

void vote(int voter_id, int candidate_index) {
    for (int i = 0; i < num_voters; i++) {
        if (voters[i].voter_id == voter_id &&!voters[i].voted) {
            voters[i].voted = 1;
            candidates[candidate_index].votes++;
            break;
        }
    }
}

void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Add candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Add voters
    add_voter("Dave");
    add_voter("Eve");

    // Vote
    vote(1, 0);
    vote(2, 1);

    // Print results
    print_results();

    return 0;
}