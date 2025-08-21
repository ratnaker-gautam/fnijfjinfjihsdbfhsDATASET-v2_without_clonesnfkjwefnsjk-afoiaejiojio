//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES_PER_CANDIDATE 100
#define MAX_VOTE_LENGTH 100
#define MAX_USERNAME_LENGTH 100

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    int vote;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* username) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[num_voters].username, username);
    voters[num_voters].vote = 0;
    num_voters++;
}

void vote(int candidate_index, int voter_index) {
    if (candidate_index < 0 || candidate_index >= num_candidates) {
        printf("Error: invalid candidate index.\n");
        return;
    }
    if (voter_index < 0 || voter_index >= num_voters) {
        printf("Error: invalid voter index.\n");
        return;
    }
    if (voters[voter_index].vote!= 0) {
        printf("Error: voter has already voted.\n");
        return;
    }
    voters[voter_index].vote = candidate_index + 1;
    candidates[candidate_index].votes++;
}

void display_results() {
    printf("Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_voter("Alice");
    add_voter("Bob");
    vote(0, 0);
    vote(1, 1);
    display_results();
    return 0;
}