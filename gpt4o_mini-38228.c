//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int id;
    int hasVoted; // 0 for no, 1 for yes
} Voter;

typedef struct {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int numCandidates;
    int numVoters;
} VotingSystem;

void initializeVotingSystem(VotingSystem *vs) {
    vs->numCandidates = 0;
    vs->numVoters = 0;
}

void addCandidate(VotingSystem *vs, const char *name) {
    if (vs->numCandidates < MAX_CANDIDATES) {
        strcpy(vs->candidates[vs->numCandidates].name, name);
        vs->candidates[vs->numCandidates].votes = 0;
        vs->numCandidates++;
        printf("Candidate '%s' added successfully!\n", name);
    } else {
        printf("Unable to add candidate, maximum limit reached!\n");
    }
}

void registerVoter(VotingSystem *vs, int voterId) {
    if (vs->numVoters < MAX_VOTERS) {
        vs->voters[vs->numVoters].id = voterId;
        vs->voters[vs->numVoters].hasVoted = 0;
        vs->numVoters++;
        printf("Voter ID '%d' registered successfully!\n", voterId);
    } else {
        printf("Unable to register voter, maximum limit reached!\n");
    }
}

void castVote(VotingSystem *vs, int voterId, int candidateIndex) {
    if (voterId < 0 || voterId >= MAX_VOTERS) {
        printf("Invalid Voter ID!\n");
        return;
    }
  
    if (vs->voters[voterId].hasVoted == 1) {
        printf("Voter ID '%d' has already cast their vote!\n", voterId);
        return;
    }
  
    if (candidateIndex < 0 || candidateIndex >= vs->numCandidates) {
        printf("Invalid Candidate Index!\n");
        return;
    }
  
    vs->candidates[candidateIndex].votes++;
    vs->voters[voterId].hasVoted = 1;
    printf("Vote cast successfully for candidate '%s' by voter ID '%d'!\n", 
           vs->candidates[candidateIndex].name, voterId);
}

void displayResults(VotingSystem *vs) {
    printf("\nElection Results:\n");
    for (int i = 0; i < vs->numCandidates; i++) {
        printf("Candidate: %s, Votes: %d\n", 
               vs->candidates[i].name, vs->candidates[i].votes);
    }
}

int main() {
    VotingSystem vs;
    initializeVotingSystem(&vs);

    // Adding candidates for the voting
    addCandidate(&vs, "Alice");
    addCandidate(&vs, "Bob");
    addCandidate(&vs, "Charlie");

    // Register voters
    registerVoter(&vs, 0);
    registerVoter(&vs, 1);
    registerVoter(&vs, 2);

    // Casting votes
    castVote(&vs, 0, 0); // Voter 0 votes for Alice
    castVote(&vs, 1, 1); // Voter 1 votes for Bob
    castVote(&vs, 2, 0); // Voter 2 votes for Alice

    // Trying to vote again
    castVote(&vs, 1, 2); // Voter 1 tries to vote again

    // Displaying the results
    displayResults(&vs);

    return 0;
}