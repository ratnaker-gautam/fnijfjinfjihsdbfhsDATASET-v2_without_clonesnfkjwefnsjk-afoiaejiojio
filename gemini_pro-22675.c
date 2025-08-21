//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the candidate and their vote count
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Function to compare two candidates based on their vote count
int compareCandidates(const void *a, const void *b) {
    Candidate *c1 = (Candidate *)a;
    Candidate *c2 = (Candidate *)b;
    return c2->votes - c1->votes;
}

// Function to print the results of the election
void printResults(Candidate *candidates, int numCandidates) {
    printf("Election Results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Initialize the candidates and their vote counts
    Candidate candidates[] = {
        {"John Smith", 0},
        {"Jane Doe", 0},
        {"Peter Jones", 0},
        {"Mary Johnson", 0},
        {"Michael Williams", 0}
    };

    // Get the number of candidates
    int numCandidates = sizeof(candidates) / sizeof(Candidate);

    // Simulate the voting process
    for (int i = 0; i < 1000; i++) {
        // Get a random candidate
        int candidateIndex = rand() % numCandidates;

        // Increment the vote count for the candidate
        candidates[candidateIndex].votes++;
    }

    // Sort the candidates based on their vote count
    qsort(candidates, numCandidates, sizeof(Candidate), compareCandidates);

    // Print the results of the election
    printResults(candidates, numCandidates);

    return 0;
}