//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of candidates
#define NUM_CANDIDATES 5

// Define the maximum number of votes a candidate can receive
#define MAX_VOTES 100

// Create an array of candidates
struct candidate {
    char *name;
    int votes;
};

struct candidate candidates[NUM_CANDIDATES] = {
    {"Candidate 1", 0},
    {"Candidate 2", 0},
    {"Candidate 3", 0},
    {"Candidate 4", 0},
    {"Candidate 5", 0}
};

// Get a random number between 0 and max
int get_random_number(int max) {
    return rand() % max;
}

// Simulate the voting process
void simulate_voting() {
    // Get a random number of votes for each candidate
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        candidates[i].votes = get_random_number(MAX_VOTES);
    }
}

// Find the winner of the election
struct candidate *find_winner() {
    // Get the candidate with the most votes
    struct candidate *winner = &candidates[0];
    for (int i = 1; i < NUM_CANDIDATES; i++) {
        if (candidates[i].votes > winner->votes) {
            winner = &candidates[i];
        }
    }

    return winner;
}

// Print the results of the election
void print_results() {
    // Print the name of the winner
    struct candidate *winner = find_winner();
    printf("The winner of the election is %s!\n", winner->name);

    // Print the number of votes each candidate received
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s received %d votes.\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate the voting process
    simulate_voting();

    // Find the winner of the election
    struct candidate *winner = find_winner();

    // Print the results of the election
    print_results();

    return 0;
}