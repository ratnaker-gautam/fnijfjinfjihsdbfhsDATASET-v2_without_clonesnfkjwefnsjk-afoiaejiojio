//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[256];
    int votes;
} Candidate;

typedef struct {
    int id;
    char name[256];
    int age;
    int party;
} Voter;

Candidate candidates[100];
Voter voters[100];
int numCandidates = 0;
int numVoters = 0;

void addCandidate(int id, char *name) {
    candidates[numCandidates].id = id;
    strcpy(candidates[numCandidates].name, name);
    candidates[numCandidates].votes = 0;
    numCandidates++;
}

void addVoter(int id, char *name, int age, int party) {
    voters[numVoters].id = id;
    strcpy(voters[numVoters].name, name);
    voters[numVoters].age = age;
    voters[numVoters].party = party;
    numVoters++;
}

void vote(int voterId, int candidateId) {
    for (int i = 0; i < numCandidates; i++) {
        if (candidates[i].id == candidateId) {
            candidates[i].votes++;
            break;
        }
    }
}

void printResults() {
    printf("Election Results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Add candidates
    addCandidate(1, "John Smith");
    addCandidate(2, "Jane Doe");
    addCandidate(3, "Bob Johnson");

    // Add voters
    addVoter(1, "Alice", 25, 1);
    addVoter(2, "Bob", 30, 2);
    addVoter(3, "Carol", 35, 3);

    // Vote
    vote(1, 1);
    vote(2, 2);
    vote(3, 3);

    // Print results
    printResults();

    return 0;
}