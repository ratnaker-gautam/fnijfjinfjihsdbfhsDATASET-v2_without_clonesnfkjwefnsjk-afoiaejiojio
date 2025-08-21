//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of candidates
#define NUM_CANDIDATES 5

// Define the struct for a candidate
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Function to initialize the candidates with default names
void init_candidates(Candidate* candidates) {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        sprintf(candidates[i].name, "Candidate %d", i + 1);
        candidates[i].votes = 0;
    }
}

// Function to print the candidates and their votes
void print_candidates(Candidate* candidates) {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Function to get the user's choice
int get_choice() {
    int choice;
    printf("Enter your choice (1-%d): ", NUM_CANDIDATES);
    scanf("%d", &choice);
    return choice - 1; // Convert to zero-based index
}

// Function to cast a vote
void vote(Candidate* candidates) {
    int choice = get_choice();
    if (choice >= 0 && choice < NUM_CANDIDATES) {
        candidates[choice].votes++;
    } else {
        printf("Invalid choice.\n");
    }
}

// Function to display the winner
void display_winner(Candidate* candidates) {
    int max_votes = 0;
    int winner = -1;
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner = i;
        }
    }
    printf("The winner is Candidate %d with %d votes.\n", winner + 1, max_votes);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Candidate candidates[NUM_CANDIDATES];
    init_candidates(candidates);

    int num_voters = 10;
    for (int i = 0; i < num_voters; i++) {
        for (int j = 0; j < 5; j++) { // Each voter casts 5 votes
            vote(candidates);
        }
    }

    print_candidates(candidates);
    display_winner(candidates);

    return 0;
}