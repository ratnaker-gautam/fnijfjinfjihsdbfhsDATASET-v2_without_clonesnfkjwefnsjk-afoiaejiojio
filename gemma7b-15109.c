//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the number of voters
#define NUM_VOTERS 10

// Define the list of voters
char voter_list[NUM_VOTERS][20] = {
    {"John Doe"},
    {"Jane Doe"},
    {"Peter Pan"},
    {"Mary Poppins"},
    {"The Wizard of Oz"},
    {"Clark Kent"},
    {"Bruce Wayne"},
    {"Spider-Man"},
    {"Iron Man"},
    {"Captain America"}
};

// Define the list of candidates
char candidate_list[5][20] = {
    {"Mr. A"},
    {"Ms. B"},
    {"Mr. C"},
    {"Ms. D"},
    {"Mr. E"}
};

// Define the votes cast
int votes[NUM_VOTERS][5] = {{0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0},
    {0, 0, 1, 0, 0},
    {0, 0, 0, 1, 0},
    {0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0},
    {0, 0, 1, 0, 0},
    {0, 0, 0, 1, 0}
};

// Function to check if a voter is eligible to vote
int is_eligible(char* voter) {
    for (int i = 0; i < NUM_VOTERS; i++) {
        if (strcmp(voter, voter_list[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to cast a vote
void cast_vote(char* voter, int candidate) {
    for (int i = 0; i < NUM_VOTERS; i++) {
        if (strcmp(voter, voter_list[i]) == 0) {
            votes[i][candidate]++;
        }
    }
}

// Function to tally the votes
void tally_votes() {
    for (int i = 0; i < 5; i++) {
        int total_votes = 0;
        for (int j = 0; j < NUM_VOTERS; j++) {
            total_votes += votes[j][i];
        }
        printf("Candidate %s received %d votes.\n", candidate_list[i], total_votes);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the voting process
    for (int i = 0; i < NUM_VOTERS; i++) {
        char* voter = voter_list[i];
        int candidate = rand() % 5;
        cast_vote(voter, candidate);
    }

    // Tally the votes
    tally_votes();

    return 0;
}