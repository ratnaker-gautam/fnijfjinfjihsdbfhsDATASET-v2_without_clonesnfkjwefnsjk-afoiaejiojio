//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int voted;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

int num_candidates;
int num_voters;

void initialize_system() {
    // Initialize the candidates
    strcpy(candidates[0].name, "Alice");
    candidates[0].votes = 0;

    strcpy(candidates[1].name, "Bob");
    candidates[1].votes = 0;

    strcpy(candidates[2].name, "Charlie");
    candidates[2].votes = 0;

    // Initialize the voters
    for (int i = 0; i < num_voters; i++) {
        strcpy(voters[i].name, "Voter");
        voters[i].voted = 0;
    }

    // Set the number of candidates and voters
    num_candidates = 3;
    num_voters = 100;
}

void cast_vote(int voter_index, int candidate_index) {
    // Check if the voter has already voted
    if (voters[voter_index].voted == 1) {
        printf("Error: Voter has already voted\n");
        return;
    }

    // Increment the vote count for the candidate
    candidates[candidate_index].votes++;

    // Mark the voter as having voted
    voters[voter_index].voted = 1;
}

void print_results() {
    // Find the winner
    int winner_index = 0;
    for (int i = 1; i < num_candidates; i++) {
        if (candidates[i].votes > candidates[winner_index].votes) {
            winner_index = i;
        }
    }

    // Print the results
    printf("The winner is: %s\n", candidates[winner_index].name);

    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Initialize the system
    initialize_system();

    // Cast some votes
    cast_vote(0, 0);
    cast_vote(1, 1);
    cast_vote(2, 2);
    cast_vote(3, 0);
    cast_vote(4, 1);
    cast_vote(5, 2);

    // Print the results
    print_results();

    return 0;
}