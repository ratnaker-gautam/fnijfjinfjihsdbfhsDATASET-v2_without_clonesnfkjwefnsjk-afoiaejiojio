//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates;
int num_voters;

void initialize() {
    num_candidates = 0;
    num_voters = 0;
}

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    strcpy(voters[num_voters].name, name);
    voters[num_voters].voted = 0;
    num_voters++;
}

void vote(char* voter_name, int candidate_index) {
    int i;

    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0 &&!voters[i].voted) {
            candidates[candidate_index].votes++;
            voters[i].voted = 1;
            break;
        }
    }
}

void print_results() {
    int i;

    printf("Election Results:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    initialize();

    add_candidate("Romeo");
    add_candidate("Juliet");
    add_candidate("Tybalt");

    add_voter("Romeo");
    add_voter("Juliet");
    add_voter("Tybalt");

    vote("Romeo", 0);
    vote("Juliet", 1);
    vote("Tybalt", 2);

    print_results();

    return 0;
}