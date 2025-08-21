//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Data structures
typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int id;
    int hasVoted;
} Voter;

// Global variables
Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int numCandidates;
int numVoters;
int totalVotes;

// Function prototypes
void initialize();
void registerVoter(int id);
void castVote(int id, int candidateIndex);
void countVotes();
void printResults();

int main() {
    // Initialize the system
    initialize();

    // Register voters
    registerVoter(1);
    registerVoter(2);
    registerVoter(3);

    // Cast votes
    castVote(1, 0);
    castVote(2, 1);
    castVote(3, 2);

    // Count the votes
    countVotes();

    // Print the results
    printResults();

    return 0;
}

void initialize() {
    // Initialize the candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].id = 0;
        voters[i].hasVoted = 0;
    }

    // Set the number of candidates and voters
    numCandidates = 3;
    numVoters = 3;
    totalVotes = 0;
}

void registerVoter(int id) {
    // Check if the voter is already registered
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].id == id) {
            printf("Voter %d is already registered.\n", id);
            return;
        }
    }

    // Register the voter
    voters[numVoters].id = id;
    voters[numVoters].hasVoted = 0;
    numVoters++;
}

void castVote(int id, int candidateIndex) {
    // Check if the voter has already voted
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].id == id && voters[i].hasVoted == 1) {
            printf("Voter %d has already voted.\n", id);
            return;
        }
    }

    // Check if the candidate index is valid
    if (candidateIndex < 0 || candidateIndex >= numCandidates) {
        printf("Invalid candidate index: %d.\n", candidateIndex);
        return;
    }

    // Cast the vote
    candidates[candidateIndex].votes++;
    totalVotes++;

    // Mark the voter as having voted
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].id == id) {
            voters[i].hasVoted = 1;
            break;
        }
    }
}

void countVotes() {
    // Count the votes for each candidate
    for (int i = 0; i < numCandidates; i++) {
        candidates[i].votes = 0;
    }
    for (int i = 0; i < numVoters; i++) {
        if (voters[i].hasVoted == 1) {
            for (int j = 0; j < numCandidates; j++) {
                if (candidates[j].name[0] == voters[i].id) {
                    candidates[j].votes++;
                    break;
                }
            }
        }
    }
}

void printResults() {
    // Print the results
    printf("Election results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
    printf("Total votes: %d\n", totalVotes);
}