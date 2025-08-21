//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

typedef struct {
    char name[50];
    int num_votes;
} candidate_t;

typedef struct {
    int voter_id;
    int voted_for;
} voter_t;

candidate_t candidates[NUM_CANDIDATES];
voter_t voters[NUM_VOTERS];

int main() {
    srand(time(NULL));

    // Initialize the candidates
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        strcpy(candidates[i].name, "Candidate ");
        candidates[i].name[strlen(candidates[i].name) + 1] = '0' + i + 1;
        candidates[i].num_votes = 0;
    }

    // Initialize the voters
    for (int i = 0; i < NUM_VOTERS; i++) {
        voters[i].voter_id = i;
        voters[i].voted_for = -1;
    }

    // Simulate the voting process
    for (int i = 0; i < NUM_VOTERS; i++) {
        int candidate_id = rand() % NUM_CANDIDATES;
        voters[i].voted_for = candidate_id;
        candidates[candidate_id].num_votes++;
    }

    // Print the results
    printf("Election Results:\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].num_votes);
    }

    // Find the winner
    int winner_id = -1;
    int max_votes = -1;
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (candidates[i].num_votes > max_votes) {
            winner_id = i;
            max_votes = candidates[i].num_votes;
        }
    }

    printf("The winner is: %s\n", candidates[winner_id].name);

    return 0;
}