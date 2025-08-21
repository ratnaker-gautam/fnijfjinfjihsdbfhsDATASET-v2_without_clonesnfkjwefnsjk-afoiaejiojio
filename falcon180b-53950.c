//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: puzzling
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
    int vote;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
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

void add_voter(char* name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    strcpy(voters[num_voters].name, name);
    num_voters++;
}

void vote(int candidate_index) {
    if (candidate_index < 0 || candidate_index >= num_candidates) {
        printf("Error: Invalid candidate index.\n");
        return;
    }

    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, candidates[candidate_index].name) == 0) {
            printf("Error: Candidate cannot vote for themselves.\n");
            return;
        }
    }

    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, voters[num_voters - 1].name) == 0) {
            printf("Error: Candidate already voted.\n");
            return;
        }
    }

    voters[num_voters - 1].vote = candidate_index;
}

void count_votes() {
    for (int i = 0; i < num_candidates; i++) {
        candidates[i].votes = 0;
    }

    for (int i = 0; i < num_voters; i++) {
        int candidate_index = voters[i].vote;
        if (candidate_index >= 0 && candidate_index < num_candidates) {
            candidates[candidate_index].votes++;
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
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");

    vote(0);
    vote(1);
    vote(2);

    count_votes();
    print_results();

    return 0;
}