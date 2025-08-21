//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTES 1000
#define MAX_VOTER_NAME_LENGTH 50

typedef struct {
    char name[MAX_VOTER_NAME_LENGTH];
    int vote;
} Voter;

typedef struct {
    char name[MAX_VOTER_NAME_LENGTH];
    int votes;
} Candidate;

Voter voters[MAX_VOTES];
Candidate candidates[MAX_CANDIDATES];
int num_candidates;
int num_votes;

void add_candidate(char* name) {
    if (num_candidates == MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_vote(char* name, int vote) {
    if (num_votes == MAX_VOTES) {
        printf("Error: Maximum number of votes reached.\n");
        return;
    }
    strcpy(voters[num_votes].name, name);
    voters[num_votes].vote = vote;
    num_votes++;
}

void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void print_votes() {
    printf("Votes:\n");
    for (int i = 0; i < num_votes; i++) {
        printf("%s voted for %s\n", voters[i].name, candidates[voters[i].vote - 1].name);
    }
}

int main() {
    srand(time(NULL));
    add_candidate("Sir William");
    add_candidate("Lady Isabella");
    add_candidate("Lord Robert");
    add_candidate("Duke Henry");
    add_candidate("Earl Edward");
    add_candidate("Baroness Mary");
    add_candidate("Countess Anne");
    add_candidate("Prince George");
    add_candidate("Princess Elizabeth");

    add_vote("Sir Thomas", 1);
    add_vote("Lady Margaret", 2);
    add_vote("Sir Richard", 3);
    add_vote("Lady Catherine", 4);
    add_vote("Sir John", 5);
    add_vote("Lady Anne", 6);
    add_vote("Sir Robert", 7);
    add_vote("Lady Eleanor", 8);
    add_vote("Sir Arthur", 9);
    add_vote("Lady Alice", 10);

    print_candidates();
    print_votes();

    return 0;
}