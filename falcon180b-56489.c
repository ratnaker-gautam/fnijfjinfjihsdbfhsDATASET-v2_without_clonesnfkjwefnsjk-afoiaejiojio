//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES 10

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    char name[50];
    int votes[MAX_CANDIDATES];
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char *name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Maximum number of voters reached.\n");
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
            if (vote_value == 1 || vote_value == -1) {
                voters[i].votes[candidate_index] += vote_value;
                candidates[candidate_index].votes += vote_value;
            } else {
                printf("Invalid vote value.\n");
            }
            return;
        }
    }
    printf("Voter not found.\n");
}

void display_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%-20s %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("John Doe");
    add_candidate("Jane Smith");
    add_voter("Alice");
    add_voter("Bob");
    vote("Alice", 0, 1);
    vote("Bob", 0, -1);
    vote("Alice", 1, 1);
    vote("Bob", 1, -1);
    display_results();
    return 0;
}