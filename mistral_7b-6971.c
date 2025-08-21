//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VOTERS 1000
#define MAX_OPTIONS 5

struct Candidate {
    char name[50];
    int votes;
};

struct Voter {
    char name[50];
    int voterID;
    int option;
};

struct Candidate candidates[MAX_OPTIONS];
struct Voter voters[MAX_VOTERS];
int numCandidates = 0;
int numVoters = 0;

void registerVoter(char *name, int voterID) {
    if (numVoters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    strcpy(voters[numVoters].name, name);
    voters[numVoters].voterID = voterID;
    numVoters++;
}

void registerCandidate(char *name) {
    if (numCandidates >= MAX_OPTIONS) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

void vote(int voterID, int option) {
    if (voterID < 1 || voterID > numVoters || option < 1 || option > numCandidates) {
        printf("Error: Invalid voter or option.\n");
        return;
    }

    voters[voterID - 1].option = option;
    candidates[option - 1].votes++;
}

void displayResults() {
    printf("\n--- Election Results ---\n");
    printf("---------------------------\n");

    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));

    // Register voters
    registerVoter("John Doe", 1);
    registerVoter("Jane Smith", 2);
    registerVoter("Bob Johnson", 3);

    // Register candidates
    registerCandidate("Option A");
    registerCandidate("Option B");
    registerCandidate("Option C");
    registerCandidate("Option D");
    registerCandidate("Option E");

    // Simulate voting
    for (int i = 0; i < numVoters; i++) {
        int voterID = voters[i].voterID;
        int option = rand() % (numCandidates + 1);

        vote(voterID, option);
    }

    // Display results
    displayResults();

    return 0;
}