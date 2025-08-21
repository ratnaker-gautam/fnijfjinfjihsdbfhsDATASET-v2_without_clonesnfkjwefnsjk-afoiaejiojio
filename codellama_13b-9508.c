//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: modular
// Modular Electronic Voting System Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Constants
#define NUM_CANDIDATES 5
#define VOTE_LIMIT 10
#define VOTE_FILE "votes.txt"

// Function Prototypes
void init_votes();
void add_vote(int candidate);
void print_votes();

// Global Variables
int votes[NUM_CANDIDATES];

int main() {
    // Initialize votes
    init_votes();

    // Loop until VOTE_LIMIT is reached
    while (1) {
        // Prompt for vote
        int vote;
        printf("Enter your vote (1-5): ");
        scanf("%d", &vote);

        // Validate vote
        if (vote < 1 || vote > NUM_CANDIDATES) {
            printf("Invalid vote.\n");
            continue;
        }

        // Add vote to candidate
        add_vote(vote);

        // Print current votes
        print_votes();

        // Check if VOTE_LIMIT is reached
        if (get_total_votes() == VOTE_LIMIT) {
            break;
        }
    }

    // Write votes to file
    write_votes();

    return 0;
}

// Initialize votes to 0
void init_votes() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        votes[i] = 0;
    }
}

// Add vote to candidate
void add_vote(int candidate) {
    votes[candidate - 1]++;
}

// Print current votes
void print_votes() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%d. %d votes\n", i + 1, votes[i]);
    }
    printf("\n");
}

// Write votes to file
void write_votes() {
    FILE *fp = fopen(VOTE_FILE, "w");
    if (fp == NULL) {
        printf("Error writing votes to file.\n");
        return;
    }

    for (int i = 0; i < NUM_CANDIDATES; i++) {
        fprintf(fp, "%d\n", votes[i]);
    }

    fclose(fp);
}

// Get total votes
int get_total_votes() {
    int total = 0;
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        total += votes[i];
    }
    return total;
}