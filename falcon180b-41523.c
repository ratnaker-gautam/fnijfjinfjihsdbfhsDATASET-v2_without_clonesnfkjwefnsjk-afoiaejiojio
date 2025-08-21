//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES 100

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    char name[50];
    int vote;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].vote = -1;
    num_voters++;
}

void vote(int voter_id, int candidate_id) {
    if (voter_id >= 0 && voter_id < num_voters && candidate_id >= 0 && candidate_id < num_candidates) {
        voters[voter_id].vote = candidate_id;
    } else {
        printf("Invalid vote.\n");
    }
}

int count_votes() {
    int total_votes = 0;
    for (int i = 0; i < num_voters; i++) {
        if (voters[i].vote >= 0) {
            candidates[voters[i].vote].votes++;
            total_votes++;
        }
    }
    return total_votes;
}

void print_results() {
    printf("\nResults:\n");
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
    int num_votes = count_votes();
    print_results();
    return 0;
}