//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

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
    candidates[candidate_index].votes++;
}

void print_results() {
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("Alan Turing");
    add_candidate("Ada Lovelace");
    add_candidate("Grace Hopper");
    add_candidate("Charles Babbage");
    add_candidate("Tim Berners-Lee");

    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");
    add_voter("Dave");

    vote(0);
    vote(1);
    vote(2);
    vote(3);
    vote(4);

    print_results();

    return 0;
}