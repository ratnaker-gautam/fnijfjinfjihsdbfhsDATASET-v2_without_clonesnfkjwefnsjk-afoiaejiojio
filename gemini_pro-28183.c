//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

struct candidate {
    char name[50];
    int votes;
};

struct voter {
    int id;
    char name[50];
    int hasVoted;
};

struct election {
    struct candidate candidates[MAX_CANDIDATES];
    struct voter voters[MAX_VOTERS];
    int numCandidates;
    int numVoters;
    int winner;
};

void initializeElection(struct election *election) {
    strcpy(election->candidates[0].name, "Alice");
    election->candidates[0].votes = 0;
    strcpy(election->candidates[1].name, "Bob");
    election->candidates[1].votes = 0;
    strcpy(election->candidates[2].name, "Charlie");
    election->candidates[2].votes = 0;
    election->numCandidates = 3;
    election->numVoters = 0;
    election->winner = -1;
}

void addVoter(struct election *election, int id, char *name) {
    if (election->numVoters >= MAX_VOTERS) {
        printf("Error: Can't add more voters. Maximum number of voters reached.\n");
        return;
    }
    election->voters[election->numVoters].id = id;
    strcpy(election->voters[election->numVoters].name, name);
    election->voters[election->numVoters].hasVoted = 0;
    election->numVoters++;
}

void vote(struct election *election, int voterId, int candidateId) {
    if (voterId < 0 || voterId >= election->numVoters) {
        printf("Error: Invalid voter ID.\n");
        return;
    }
    if (candidateId < 0 || candidateId >= election->numCandidates) {
        printf("Error: Invalid candidate ID.\n");
        return;
    }
    if (election->voters[voterId].hasVoted) {
        printf("Error: Voter has already voted.\n");
        return;
    }
    election->voters[voterId].hasVoted = 1;
    election->candidates[candidateId].votes++;
}

void tallyVotes(struct election *election) {
    int maxVotes = 0;
    for (int i = 0; i < election->numCandidates; i++) {
        if (election->candidates[i].votes > maxVotes) {
            maxVotes = election->candidates[i].votes;
            election->winner = i;
        }
    }
}

void printResults(struct election *election) {
    printf("Election results:\n");
    for (int i = 0; i < election->numCandidates; i++) {
        printf("%s: %d votes\n", election->candidates[i].name, election->candidates[i].votes);
    }
    printf("The winner is: %s\n", election->candidates[election->winner].name);
}

int main() {
    struct election election;
    initializeElection(&election);
    addVoter(&election, 1, "John Smith");
    addVoter(&election, 2, "Jane Doe");
    addVoter(&election, 3, "Joe Brown");
    vote(&election, 1, 0);
    vote(&election, 2, 1);
    vote(&election, 3, 2);
    tallyVotes(&election);
    printResults(&election);
    return 0;
}