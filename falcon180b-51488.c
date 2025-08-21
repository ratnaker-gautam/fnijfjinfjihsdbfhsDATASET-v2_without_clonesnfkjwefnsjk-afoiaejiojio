//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES 5
#define MAX_VOTE_LENGTH 100

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes;
} candidate_t;

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes[MAX_CANDIDATES];
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;

    num_candidates++;
}

void add_voter(char *name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: maximum number of voters reached.\n");
        return;
    }

    strcpy(voters[num_voters].name, name);

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        voters[num_voters].votes[i] = 0;
    }

    num_voters++;
}

void vote(char *voter_name, int candidate_index, int vote_value) {
    int i;

    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voters[i].votes[candidate_index] += vote_value;
            candidates[candidate_index].votes += vote_value;

            return;
        }
    }

    printf("Error: voter not found.\n");
}

void print_results() {
    printf("\nResults:\n");

    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("Candidate 1");
    add_candidate("Candidate 2");
    add_candidate("Candidate 3");

    add_voter("Voter 1");
    add_voter("Voter 2");
    add_voter("Voter 3");

    vote("Voter 1", 0, 3);
    vote("Voter 2", 1, 2);
    vote("Voter 3", 0, 1);

    print_results();

    return 0;
}