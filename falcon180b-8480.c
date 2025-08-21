//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTER_NAME_LENGTH 50
#define MAX_CANDIDATE_NAME_LENGTH 50

typedef struct {
    char name[MAX_CANDIDATE_NAME_LENGTH];
    int votes;
} candidate_t;

typedef struct {
    char name[MAX_VOTER_NAME_LENGTH];
    int voted;
    int vote_index;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

int candidate_count = 0;
int voter_count = 0;

void add_candidate(char* name) {
    if (candidate_count >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[candidate_count].name, name);
    candidates[candidate_count].votes = 0;
    candidate_count++;
}

void add_voter(char* name) {
    if (voter_count >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[voter_count].name, name);
    voters[voter_count].voted = 0;
    voters[voter_count].vote_index = -1;
    voter_count++;
}

void vote(int voter_index, int candidate_index) {
    if (voter_index >= voter_count || candidate_index >= candidate_count) {
        printf("Error: Invalid vote.\n");
        return;
    }
    if (voters[voter_index].voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }
    voters[voter_index].voted = 1;
    voters[voter_index].vote_index = candidate_index;
    candidates[candidate_index].votes++;
}

void display_results() {
    printf("Election Results:\n");
    for (int i = 0; i < candidate_count; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("John");
    add_candidate("Jane");
    add_candidate("Bob");
    add_candidate("Alice");
    add_candidate("Charlie");
    add_candidate("David");
    add_candidate("Eve");
    add_candidate("Frank");
    add_candidate("Grace");
    add_candidate("Hank");

    add_voter("User");
    vote(0, 1);
    vote(0, 3);
    vote(0, 5);
    vote(0, 7);
    vote(0, 9);
    display_results();

    return 0;
}