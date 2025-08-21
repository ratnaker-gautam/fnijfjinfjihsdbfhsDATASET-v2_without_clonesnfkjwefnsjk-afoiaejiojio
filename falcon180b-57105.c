//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES 10000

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
        printf("Error: Too many candidates.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Too many voters.\n");
        return;
    }
    strcpy(voters[num_voters].name, name);
    num_voters++;
}

void vote(char* voter_name, int candidate_index) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            if (candidate_index >= 0 && candidate_index < num_candidates) {
                candidates[candidate_index].votes++;
                voters[i].vote = candidate_index;
                printf("%s voted for %s.\n", voters[i].name, candidates[candidate_index].name);
            } else {
                printf("Error: Invalid candidate.\n");
            }
            return;
        }
    }
    printf("Error: Voter not found.\n");
}

void display_results() {
    int i;
    printf("\nElection Results:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void main() {
    srand(time(NULL));
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");
    vote("Alice", 0);
    vote("Bob", 1);
    vote("Charlie", 2);
    display_results();
}