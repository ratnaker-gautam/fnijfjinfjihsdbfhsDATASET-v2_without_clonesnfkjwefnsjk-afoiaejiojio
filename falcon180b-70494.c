//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Defining the structure for the candidates
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Function to compare the names of the candidates
int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

// Function to sort the candidates alphabetically
void sortCandidates(Candidate candidates[], int numCandidates) {
    qsort(candidates, numCandidates, sizeof(Candidate), compare);
}

// Function to display the candidates and their vote counts
void displayCandidates(Candidate candidates[], int numCandidates) {
    printf("Candidate\tVotes\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s\t%d\n", candidates[i].name, candidates[i].votes);
    }
}

// Function to cast a vote
void vote(Candidate candidates[], int numCandidates, char *name) {
    for (int i = 0; i < numCandidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            candidates[i].votes++;
            return;
        }
    }
    printf("Invalid candidate name: %s\n", name);
}

// Function to get the winner of the election
Candidate getWinner(Candidate candidates[], int numCandidates) {
    Candidate winner = { "", 0 };
    for (int i = 0; i < numCandidates; i++) {
        if (winner.votes < candidates[i].votes) {
            winner = candidates[i];
        }
    }
    return winner;
}

int main() {
    // Declare the candidates
    Candidate candidates[10];
    int numCandidates = 0;

    // Add the candidates
    strcpy(candidates[numCandidates].name, "John Doe");
    candidates[numCandidates].votes = 0;
    numCandidates++;

    strcpy(candidates[numCandidates].name, "Jane Smith");
    candidates[numCandidates].votes = 0;
    numCandidates++;

    strcpy(candidates[numCandidates].name, "Bob Johnson");
    candidates[numCandidates].votes = 0;
    numCandidates++;

    // Sort the candidates alphabetically
    sortCandidates(candidates, numCandidates);

    // Display the candidates and their vote counts
    displayCandidates(candidates, numCandidates);

    // Cast votes
    vote(candidates, numCandidates, "John Doe");
    vote(candidates, numCandidates, "Jane Smith");
    vote(candidates, numCandidates, "Bob Johnson");
    vote(candidates, numCandidates, "John Doe");

    // Display the candidates and their vote counts
    displayCandidates(candidates, numCandidates);

    // Get the winner of the election
    Candidate winner = getWinner(candidates, numCandidates);
    printf("The winner is: %s\n", winner.name);

    return 0;
}