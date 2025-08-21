//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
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

void init_candidates() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }
}

void init_voters() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].name[0] = '\0';
        voters[i].voted = 0;
    }
}

int add_candidate(char* name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            return i;
        }
    }
    return -1;
}

int add_voter(char* name) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            return i;
        }
    }
    return -1;
}

void vote(int voter_id, int candidate_id) {
    if (voter_id >= 0 && voter_id < MAX_VOTERS &&
        candidate_id >= 0 && candidate_id < MAX_CANDIDATES) {
        voters[voter_id].voted = 1;
        candidates[candidate_id].votes++;
    }
}

void print_results() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > 0) {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    init_candidates();
    init_voters();

    add_candidate("Romeo");
    add_candidate("Juliet");

    add_voter("Mercutio");
    add_voter("Tybalt");
    add_voter("Nurse");

    vote(0, 0);
    vote(1, 0);
    vote(2, 1);

    print_results();

    return 0;
}