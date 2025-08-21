//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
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
    num_voters++;
}

void vote(int candidate_index, int voter_index) {
    if(candidate_index >= 0 && candidate_index < num_candidates &&
       voter_index >= 0 && voter_index < num_voters) {
        candidates[candidate_index].votes++;
        voters[voter_index].vote = candidate_index;
    } else {
        printf("Invalid candidate or voter index.\n");
    }
}

void print_results() {
    for(int i = 0; i < num_candidates; i++) {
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
    add_voter("Dave");

    vote(0, 0);
    vote(0, 1);
    vote(1, 0);
    vote(1, 1);
    vote(1, 2);

    print_results();

    return 0;
}