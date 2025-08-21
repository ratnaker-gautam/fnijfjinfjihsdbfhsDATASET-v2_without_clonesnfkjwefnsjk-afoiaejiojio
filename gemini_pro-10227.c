//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for the candidates and voters
struct candidate {
    int id;
    char *name;
    int votes;
};

struct voter {
    int id;
    int voted;
};

// Define the function to generate a random number
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Define the function to initialize the candidates
void init_candidates(struct candidate *candidates, int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        candidates[i].id = i + 1;
        candidates[i].name = malloc(10 * sizeof(char));
        sprintf(candidates[i].name, "Candidate %d", i + 1);
        candidates[i].votes = 0;
    }
}

// Define the function to initialize the voters
void init_voters(struct voter *voters, int num_voters) {
    for (int i = 0; i < num_voters; i++) {
        voters[i].id = i + 1;
        voters[i].voted = 0;
    }
}

// Define the function to cast a vote
void cast_vote(struct candidate *candidates, int num_candidates, struct voter *voter) {
    // Get the voter's choice
    int choice = rand_int(1, num_candidates);

    // Increment the vote count for the chosen candidate
    candidates[choice - 1].votes++;

    // Mark the voter as having voted
    voter->voted = 1;
}

// Define the function to count the votes
int count_votes(struct candidate *candidates, int num_candidates) {
    int total_votes = 0;

    for (int i = 0; i < num_candidates; i++) {
        total_votes += candidates[i].votes;
    }

    return total_votes;
}

// Define the function to find the winner
struct candidate *find_winner(struct candidate *candidates, int num_candidates) {
    // Find the candidate with the most votes
    int max_votes = 0;
    struct candidate *winner = NULL;

    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner = &candidates[i];
        }
    }

    return winner;
}

// Define the main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the candidates
    struct candidate candidates[MAX_CANDIDATES];
    int num_candidates = 5;
    init_candidates(candidates, num_candidates);

    // Initialize the voters
    struct voter voters[MAX_VOTERS];
    int num_voters = 100;
    init_voters(voters, num_voters);

    // Cast the votes
    for (int i = 0; i < num_voters; i++) {
        cast_vote(candidates, num_candidates, &voters[i]);
    }

    // Count the votes
    int total_votes = count_votes(candidates, num_candidates);

    // Find the winner
    struct candidate *winner = find_winner(candidates, num_candidates);

    // Print the results
    printf("Total votes: %d\n", total_votes);
    printf("Winner: %s (%d votes)\n", winner->name, winner->votes);

    // Free the memory allocated for the candidates and voters
    for (int i = 0; i < num_candidates; i++) {
        free(candidates[i].name);
    }

    return 0;
}