//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES 100
#define MAX_VOTE_LENGTH 20

// Candidate structure
typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes;
} Candidate;

// Voter structure
typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes[MAX_CANDIDATES];
} Voter;

// Function to add a candidate to the list
void addCandidate(Candidate candidates[], int numCandidates, char name[MAX_VOTE_LENGTH]) {
    int i;
    for(i=0; i<numCandidates; i++) {
        if(strcmp(candidates[i].name, name) == 0) {
            printf("Candidate already exists.\n");
            return;
        }
    }
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

// Function to add a vote to a candidate
void addVote(Candidate candidates[], int numCandidates, Voter voters[], int numVoters, char name[MAX_VOTE_LENGTH]) {
    int i, j;
    for(i=0; i<numVoters; i++) {
        if(strcmp(voters[i].name, name) == 0) {
            for(j=0; j<numCandidates; j++) {
                if(strcmp(candidates[j].name, name) == 0) {
                    candidates[j].votes++;
                    break;
                }
            }
            printf("Vote added.\n");
            return;
        }
    }
    printf("Voter not found.\n");
}

// Function to display the vote count for each candidate
void displayVotes(Candidate candidates[], int numCandidates) {
    int i;
    for(i=0; i<numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int numCandidates = 0, numVoters = 0;
    char input[MAX_VOTE_LENGTH];

    // Initialize candidate list
    addCandidate(candidates, numCandidates, "John Smith");
    addCandidate(candidates, numCandidates, "Jane Doe");
    addCandidate(candidates, numCandidates, "Bob Johnson");

    // Add voters
    addVote(candidates, numCandidates, voters, numVoters, "Alice");
    addVote(candidates, numCandidates, voters, numVoters, "Bob");

    // Display vote count
    displayVotes(candidates, numCandidates);

    return 0;
}