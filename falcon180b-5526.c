//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES_PER_VOTER 10
#define MAX_VOTE_LENGTH 50

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes;
} candidate;

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes[MAX_CANDIDATES];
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
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        voters[num_voters].votes[i] = 0;
    }
    num_voters++;
}

void vote(char* voter_name, int candidate_index) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voters[i].votes[candidate_index]++;
            break;
        }
    }
}

void print_results() {
    int i, j;
    for (i = 0; i < num_candidates; i++) {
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

    vote("Alice", 0);
    vote("Alice", 1);
    vote("Bob", 0);
    vote("Charlie", 0);
    vote("Charlie", 1);

    print_results();

    return 0;
}