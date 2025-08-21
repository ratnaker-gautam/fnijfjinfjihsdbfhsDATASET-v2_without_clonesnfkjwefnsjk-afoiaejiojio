//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the structure of a voter
typedef struct Voter {
    char name[255];
    int vote;
    time_t timestamp;
} Voter;

// Create an array of voters
Voter voters[MAX_VOTERS];

// Function to add a voter
void addVoter(char *name) {
    int i = 0;
    for (i = 0; i < MAX_VOTERS && voters[i].name[0] != '\0'; i++) {}
    strcpy(voters[i].name, name);
    voters[i].vote = 0;
    voters[i].timestamp = time(NULL);
}

// Function to vote
void vote(char *name, int vote) {
    int i = 0;
    for (i = 0; i < MAX_VOTERS && voters[i].name[0] != '\0'; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            voters[i].vote = vote;
            voters[i].timestamp = time(NULL);
            return;
        }
    }
    printf("Error: Voter not found.\n");
}

// Function to display the results
void displayResults() {
    int i = 0;
    int totalVotes = 0;
    for (i = 0; i < MAX_VOTERS && voters[i].name[0] != '\0'; i++) {
        totalVotes += voters[i].vote;
    }
    printf("Total votes: %d\n", totalVotes);
    printf("Results:\n");
    for (i = 0; i < MAX_VOTERS && voters[i].name[0] != '\0'; i++) {
        printf("%s: %d vote\n", voters[i].name, voters[i].vote);
    }
}

int main() {
    addVoter("John Doe");
    addVoter("Jane Doe");
    addVoter("Bill Smith");
    vote("John Doe", 1);
    vote("Jane Doe", 2);
    vote("Bill Smith", 3);
    displayResults();

    return 0;
}