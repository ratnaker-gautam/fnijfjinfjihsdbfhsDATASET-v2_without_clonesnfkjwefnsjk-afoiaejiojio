//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char voterID[50];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int candidateCount = 0;
int voterCount = 0;

void addCandidate(char* name) {
    if (candidateCount < MAX_CANDIDATES) {
        strcpy(candidates[candidateCount].name, name);
        candidates[candidateCount].votes = 0;
        candidateCount++;
    } else {
        printf("Cannot add more candidates.\n");
    }
}

void registerVoter(char* voterID) {
    if (voterCount < MAX_VOTERS) {
        strcpy(voters[voterCount].voterID, voterID);
        voters[voterCount].hasVoted = 0;
        voterCount++;
    } else {
        printf("Cannot register more voters.\n");
    }
}

int findVoter(char* voterID) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            return i;
        }
    }
    return -1;
}

void castVote(char* voterID, char* candidateName) {
    int voterIndex = findVoter(voterID);
    if (voterIndex == -1) {
        printf("Voter not registered.\n");
        return;
    }
    if (voters[voterIndex].hasVoted) {
        printf("Voter has already cast a vote.\n");
        return;
    }
    
    for (int i = 0; i < candidateCount; i++) {
        if (strcmp(candidates[i].name, candidateName) == 0) {
            candidates[i].votes++;
            voters[voterIndex].hasVoted = 1;
            printf("Vote cast for %s by voter %s.\n", candidateName, voterID);
            return;
        }
    }
    printf("Candidate not found.\n");
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");
    addCandidate("Diana");
    addCandidate("Edward");

    registerVoter("Voter001");
    registerVoter("Voter002");
    registerVoter("Voter003");

    castVote("Voter001", "Alice");
    castVote("Voter001", "Bob"); // This should fail; Voter001 has already voted
    castVote("Voter002", "Charlie");
    castVote("Voter003", "Diana");
    castVote("Voter003", "Edward"); // This should fail; Voter003 has already voted
    castVote("Voter001", "Edward"); // This should fail; Voter001 has already voted

    displayResults();
    
    return 0;
}