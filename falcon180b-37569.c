//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES_PER_VOTER 3

typedef struct {
    char name[50];
    int votes[MAX_VOTES_PER_VOTER];
    int numVotes;
} Candidate;

typedef struct {
    char name[50];
    int voterID;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int numCandidates = 0;
int numVoters = 0;

void addCandidate(char* name) {
    if (numCandidates >= MAX_CANDIDATES) {
        printf("Max number of candidates reached.\n");
        return;
    }
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].numVotes = 0;
    numCandidates++;
}

void addVoter(char* name) {
    if (numVoters >= MAX_VOTERS) {
        printf("Max number of voters reached.\n");
        return;
    }
    strcpy(voters[numVoters].name, name);
    voters[numVoters].voterID = numVoters + 1;
    numVoters++;
}

int getCandidateIndex(char* name) {
    for (int i = 0; i < numCandidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int getVoterIndex(char* name) {
    for (int i = 0; i < numVoters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void vote(char* voterName, int candidateIndex, int voteCount) {
    int voterIndex = getVoterIndex(voterName);
    if (voterIndex == -1) {
        printf("Voter not found.\n");
        return;
    }
    int candidateIndex2 = getCandidateIndex(candidates[candidateIndex].name);
    if (candidateIndex2 == -1) {
        printf("Candidate not found.\n");
        return;
    }
    for (int i = 0; i < MAX_VOTES_PER_VOTER; i++) {
        if (candidates[candidateIndex2].votes[i] == 0) {
            candidates[candidateIndex2].votes[i] = voteCount;
            candidates[candidateIndex2].numVotes++;
            printf("Vote for %s by %s recorded.\n", candidates[candidateIndex2].name, voters[voterIndex].name);
            break;
        }
    }
}

void displayResults() {
    printf("\nResults:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].numVotes);
    }
}

int main() {
    addCandidate("Candidate 1");
    addCandidate("Candidate 2");
    addCandidate("Candidate 3");
    addVoter("Voter 1");
    addVoter("Voter 2");
    addVoter("Voter 3");
    vote("Voter 1", 0, 2);
    vote("Voter 2", 1, 1);
    vote("Voter 3", 2, 3);
    displayResults();
    return 0;
}