//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: light-weight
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
    char voterID[10];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int candidateCount = 0;
int voterCount = 0;

void initializeCandidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Ethan");
    
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void initializeVoters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        sprintf(voters[i].voterID, "VOTER%d", i + 1);
        voters[i].hasVoted = 0;
    }
}

int isVoterEligible(char *voterID) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            return !voters[i].hasVoted;
        }
    }
    return 0; // Voter not found
}

void castVote(char *voterID, int candidateIndex) {
    if (isVoterEligible(voterID)) {
        voters[voterCount].hasVoted = 1;
        voters[voterCount].voterID;
        voters[voterCount].hasVoted = 1;
        candidates[candidateIndex].votes++;
        voterCount++;
        printf("Vote cast for %s successfully!\n", candidates[candidateIndex].name);
    } else {
        printf("You have already voted or voter ID is invalid.\n");
    }
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void displayCandidates() {
    printf("\nAvailable Candidates:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int main() {
    initializeCandidates();
    candidateCount = MAX_CANDIDATES;
    initializeVoters();
    
    char voterID[10];
    int candidateChoice;
    
    char continueVoting;
    
    do {
        printf("Enter your Voter ID: ");
        scanf("%s", voterID);
        
        if (isVoterEligible(voterID)) {
            displayCandidates();
            
            printf("Choose a candidate to vote for (1 - %d): ", candidateCount);
            scanf("%d", &candidateChoice);
            
            if (candidateChoice > 0 && candidateChoice <= candidateCount) {
                castVote(voterID, candidateChoice - 1);
            } else {
                printf("Invalid choice. Please try again.\n");
            }
        } else {
            printf("You have already voted or voter ID is invalid.\n");
        }
        
        printf("Do you want to continue voting? (y/n): ");
        scanf(" %c", &continueVoting);
        
    } while (continueVoting == 'y' && voterCount < MAX_VOTERS);
    
    displayResults();
    
    return 0;
}