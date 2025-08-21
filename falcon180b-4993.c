//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CANDIDATES 100
#define MAX_VOTERS 1000
#define MAX_VOTES_PER_VOTER 10

typedef struct {
    char name[100];
    int votes;
} candidate_t;

typedef struct {
    char name[100];
    int votes[MAX_CANDIDATES];
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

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

void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", i+1, candidates[i].name);
    }
}

void print_voters() {
    printf("Voters:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("%d. %s\n", i+1, voters[i].name);
    }
}

int main() {
    srand(time(NULL));

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter("Dave");
    add_voter("Eve");

    print_candidates();
    print_voters();

    int choice;
    printf("Enter your choice of candidate (1-%d): ", num_candidates);
    scanf("%d", &choice);

    for (int i = 0; i < MAX_VOTES_PER_VOTER; i++) {
        int candidate_index;
        printf("Enter the index of the candidate you want to vote for (1-%d): ", num_candidates);
        scanf("%d", &candidate_index);
        voters[0].votes[candidate_index-1]++;
        candidates[candidate_index-1].votes++;
    }

    print_candidates();
    print_voters();

    return 0;
}