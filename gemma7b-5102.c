//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of voters
#define NUM_VOTERS 100

// Define the structure of a voter
typedef struct voter {
    char name[50];
    int vote;
} voter;

// Create an array of voters
voter voters[NUM_VOTERS];

// Function to read the voter's name and vote
void read_voter_info(int index) {
    printf("Enter your name: ");
    scanf("%s", voters[index].name);

    printf("Enter your vote (1-5): ");
    scanf("%d", &voters[index].vote);
}

// Function to vote
void vote(int candidate) {
    // Iterate over the array of voters
    for (int i = 0; i < NUM_VOTERS; i++) {
        // If the voter has not voted yet
        if (voters[i].vote == 0) {
            // Ask the voter to vote
            read_voter_info(i);

            // If the voter's vote is for the candidate
            if (voters[i].vote == candidate) {
                // Set the voter's vote
                voters[i].vote = candidate;
            }
        }
    }
}

// Function to print the results
void print_results() {
    // Calculate the total number of votes for each candidate
    int total_votes[5] = {0};
    for (int i = 0; i < NUM_VOTERS; i++) {
        total_votes[voters[i].vote]++;
    }

    // Print the results
    printf("The results of the election are:\n");
    for (int i = 1; i <= 5; i++) {
        printf("Candidate %d: %d votes\n", i, total_votes[i]);
    }
}

int main() {
    // Initialize the voters
    for (int i = 0; i < NUM_VOTERS; i++) {
        voters[i].vote = 0;
    }

    // Vote
    vote(2);

    // Print the results
    print_results();

    return 0;
}