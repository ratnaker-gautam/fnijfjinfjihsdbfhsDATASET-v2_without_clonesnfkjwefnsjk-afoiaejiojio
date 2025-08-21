//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    int id;
    int voted;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

int num_candidates;
int num_voters;

void add_candidate(char *name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(int id) {
    voters[num_voters].id = id;
    voters[num_voters].voted = 0;
    num_voters++;
}

int vote(int voter_id, int candidate_id) {
    if (voter_id < 0 || voter_id >= num_voters) {
        return -1;
    }
    if (candidate_id < 0 || candidate_id >= num_candidates) {
        return -1;
    }
    if (voters[voter_id].voted) {
        return -1;
    }
    candidates[candidate_id].votes++;
    voters[voter_id].voted = 1;
    return 0;
}

int count_votes() {
    int max_votes = 0;
    int winner = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner = i;
        }
    }
    return winner;
}

int main() {
    // Initialize the voting system
    num_candidates = 0;
    num_voters = 0;

    // Add candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Carol");

    // Add voters
    add_voter(1);
    add_voter(2);
    add_voter(3);

    // Vote
    vote(1, 0);
    vote(2, 1);
    vote(3, 2);

    // Count the votes
    int winner = count_votes();

    // Print the winner
    printf("The winner is %s\n", candidates[winner].name);

    return 0;
}