//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES 100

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

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name) {
    strcpy(voters[num_voters].name, name);
    num_voters++;
}

int get_candidate_index(char* name) {
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int get_voter_index(char* name) {
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    add_candidate("Candidate 1");
    add_candidate("Candidate 2");
    add_candidate("Candidate 3");

    add_voter("Voter 1");
    add_voter("Voter 2");

    int candidate_index = get_candidate_index("Candidate 2");
    int voter_index = get_voter_index("Voter 1");

    printf("Voter %s voted for candidate %s\n", voters[voter_index].name, candidates[candidate_index].name);

    return 0;
}