//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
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

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    num_candidates++;
}

void add_voter(char* name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    strcpy(voters[num_voters].name, name);
    memset(voters[num_voters].votes, 0, sizeof(int) * MAX_CANDIDATES);
    num_voters++;
}

void cast_vote(char* voter_name, int candidate_index) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (!strcmp(voters[i].name, voter_name)) {
            voters[i].votes[candidate_index]++;
            break;
        }
    }
}

void print_results() {
    int i, j;
    printf("Election Results:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("Candidate %s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    printf("\n");
    for (i = 0; i < num_voters; i++) {
        printf("Voter %s:\n", voters[i].name);
        for (j = 0; j < num_candidates; j++) {
            if (voters[i].votes[j] > 0) {
                printf(" - %s: %d votes\n", candidates[j].name, voters[i].votes[j]);
            }
        }
        printf("\n");
    }
}

int main() {
    int i;

    add_candidate("John Doe");
    add_candidate("Jane Smith");
    add_candidate("Bob Johnson");

    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");

    cast_vote("Alice", 0);
    cast_vote("Alice", 1);
    cast_vote("Bob", 0);
    cast_vote("Bob", 1);
    cast_vote("Charlie", 0);
    cast_vote("Charlie", 1);

    print_results();

    return 0;
}