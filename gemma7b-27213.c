//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Define the number of voters
#define NUM_VOTERS 100

// Define the candidate list
#define NUM_CANDIDATES 5

// Define the ballot structure
typedef struct Ballot {
    char candidate_name[20];
    int vote_count;
} Ballot;

// Create the ballot list
Ballot ballots[NUM_VOTERS];

// Function to cast a vote
void cast_vote(char candidate_name) {
    for (int i = 0; i < NUM_VOTERS; i++) {
        if (ballots[i].candidate_name == candidate_name) {
            ballots[i].vote_count++;
            break;
        }
    }
}

// Function to print the results
void print_results() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", ballots[i].candidate_name, ballots[i].vote_count);
    }
}

int main() {
    // Register voters
    for (int i = 0; i < NUM_VOTERS; i++) {
        ballots[i].candidate_name[0] = '\0';
        ballots[i].vote_count = 0;
    }

    // Cast votes
    cast_vote("John Doe");
    cast_vote("Jane Doe");
    cast_vote("Bill Smith");

    // Print results
    print_results();

    return 0;
}