//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the maximum number of votes for each voter
#define MAX_VOTES 5

// Define the structure of a voter
typedef struct Voter {
    char name[20];
    int votes[MAX_VOTES];
    int vote_count;
} Voter;

// Create an array of voters
Voter voters[MAX_VOTERS];

// Function to add a voter
void add_voter(char *name) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].vote_count == 0) {
            strcpy(voters[i].name, name);
            voters[i].vote_count = 0;
            return;
        }
    }

    // If all voters are full, print an error message
    printf("Error: The system is full.\n");
}

// Function to cast a vote
void cast_vote(char *name, int vote) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            if (voters[i].vote_count < MAX_VOTES) {
                voters[i].votes[voters[i].vote_count] = vote;
                voters[i].vote_count++;
                return;
            } else {
                printf("Error: You have already voted.\n");
            }
        }
    }

    // If the voter is not found, print an error message
    printf("Error: The voter is not found.\n");
}

// Function to display the results
void display_results() {
    int total_votes = 0;
    for (int i = 0; i < MAX_VOTERS; i++) {
        total_votes += voters[i].vote_count;
    }

    printf("Total votes: %d\n", total_votes);

    for (int i = 0; i < MAX_VOTERS; i++) {
        printf("%s: %d votes\n", voters[i].name, voters[i].vote_count);
    }
}

int main() {
    // Add some voters
    add_voter("John Doe");
    add_voter("Jane Doe");
    add_voter("Bill Smith");

    // Cast some votes
    cast_vote("John Doe", 1);
    cast_vote("Jane Doe", 2);
    cast_vote("Bill Smith", 3);

    // Display the results
    display_results();

    return 0;
}