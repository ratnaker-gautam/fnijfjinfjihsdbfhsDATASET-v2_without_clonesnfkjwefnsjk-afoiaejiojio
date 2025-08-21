//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_NAME_LENGTH 50
#define MAX_VOTE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int vote[MAX_CANDIDATES];
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char name[MAX_NAME_LENGTH]) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char name[MAX_NAME_LENGTH]) {
    strcpy(voters[num_voters].name, name);
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        voters[num_voters].vote[i] = 0;
    }
    num_voters++;
}

void vote(char voter_name[MAX_NAME_LENGTH], int candidate_index, int vote_count) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voters[i].vote[candidate_index] += vote_count;
            candidates[candidate_index].votes += vote_count;
            break;
        }
    }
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
    add_candidate("Candidate 4");
    add_candidate("Candidate 5");

    add_voter("Voter 1");
    add_voter("Voter 2");
    add_voter("Voter 3");
    add_voter("Voter 4");
    add_voter("Voter 5");

    vote("Voter 1", 0, 3);
    vote("Voter 2", 1, 2);
    vote("Voter 3", 1, 1);
    vote("Voter 4", 2, 5);
    vote("Voter 5", 3, 4);

    print_results();

    return 0;
}