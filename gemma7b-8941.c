//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the maximum number of votes for a candidate
#define MAX_VOTES 10

// Define the candidate structure
typedef struct candidate {
    char name[20];
    int votes;
} candidate;

// Create an array of candidates
candidate candidates[MAX_VOTERS];

// Function to add a candidate
void addCandidate(char *name) {
    int i = 0;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (candidates[i].name == NULL) {
            strcpy(candidates[i].name, name);
            candidates[i].votes = 0;
            return;
        }
    }
    printf("Error: Maximum number of candidates reached.\n");
}

// Function to vote for a candidate
void voteForCandidate(char *name) {
    int i = 0;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            candidates[i].votes++;
            return;
        }
    }
    printf("Error: Candidate not found.\n");
}

// Function to print the results
void printResults() {
    int i = 0;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (candidates[i].name != NULL) {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
    printf("-----------------------\n");
    printf("Winner: %s\n", candidates[0].name);
}

int main() {
    // Add candidates
    addCandidate("John Doe");
    addCandidate("Jane Doe");
    addCandidate("Bill Smith");

    // Vote for candidates
    voteForCandidate("John Doe");
    voteForCandidate("Jane Doe");
    voteForCandidate("Bill Smith");

    // Print results
    printResults();

    return 0;
}