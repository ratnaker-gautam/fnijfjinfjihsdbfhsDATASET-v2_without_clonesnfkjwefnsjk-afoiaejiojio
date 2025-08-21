//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: optimized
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
    char name[50];
    int voterID;
    int voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

void addCandidate(char* name) {
    int i;
    for(i=0; i<MAX_CANDIDATES; i++) {
        if(candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            candidates[i].votes = 0;
            return;
        }
    }
}

void addVoter(char* name, int voterID) {
    int i;
    for(i=0; i<MAX_VOTERS; i++) {
        if(voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            voters[i].voterID = voterID;
            voters[i].voted = 0;
            return;
        }
    }
}

void vote(int voterID, int candidateID) {
    int i;
    for(i=0; i<MAX_VOTERS; i++) {
        if(voters[i].voterID == voterID &&!voters[i].voted) {
            voters[i].voted = 1;
            candidates[candidateID-1].votes++;
            printf("Voter %s has voted for candidate %s.\n", voters[i].name, candidates[candidateID-1].name);
            return;
        }
    }
}

void displayResults() {
    int i;
    for(i=0; i<MAX_CANDIDATES; i++) {
        if(candidates[i].name[0]!= '\0') {
            printf("Candidate %s has %d votes.\n", candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    int i;
    for(i=0; i<MAX_CANDIDATES; i++) {
        addCandidate("Candidate ");
    }
    for(i=0; i<MAX_VOTERS; i++) {
        addVoter("Voter ", i+1);
    }
    for(i=0; i<MAX_VOTERS; i++) {
        vote(i+1, rand()%MAX_CANDIDATES+1);
    }
    displayResults();
    return 0;
}