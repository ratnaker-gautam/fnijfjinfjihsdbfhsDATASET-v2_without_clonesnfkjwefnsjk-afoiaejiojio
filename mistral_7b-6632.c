//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];
int num_candidates = 0;
int voters[MAX_VOTERS][2]; // array to store voter id and vote
int num_voters = 0;

void add_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Maximum number of candidates reached!\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void register_voter(int voter_id) {
    if (num_voters >= MAX_VOTERS) {
        printf("Maximum number of voters reached!\n");
        return;
    }
    voters[num_voters][0] = voter_id;
    voters[num_voters][1] = -1; // -1 signifies uncasted vote
    num_voters++;
}

void cast_vote(int voter_id, int candidate_id) {
    for (int i = 0; i < num_voters; i++) {
        if (voters[i][0] == voter_id) {
            if (voters[i][1] != -1) {
                printf("You have already casted your vote!\n");
                return;
            }
            voters[i][1] = candidate_id;
            candidates[candidate_id].votes++;
            printf("Vote casted successfully!\n");
            break;
        }
    }
}

void display_results() {
    printf("\n*** ELECTRONIC VOTING SYSTEM RESULTS ***\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("\n%s : %d votes", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    char candidate_name[50];
    int voter_id, candidate_id;

    printf("Welcome to the Electronic Voting System\n");

    // Adding Candidates
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Rajesh Patel");

    // Registering Voters
    register_voter(1);
    register_voter(2);
    register_voter(3);

    // Casting Votes
    cast_vote(1, 0);
    cast_vote(2, 1);
    cast_vote(3, 2);

    // Displaying Results
    display_results();

    return 0;
}