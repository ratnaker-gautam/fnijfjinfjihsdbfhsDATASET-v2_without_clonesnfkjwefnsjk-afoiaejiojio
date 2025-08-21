//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: creative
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
    strcpy(candidates[4].name, "Edward");
    
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
    
    candidateCount = MAX_CANDIDATES;
}

void initializeVoters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        sprintf(voters[i].voterID, "VOTER%d", i + 1);
        voters[i].hasVoted = 0;
    }
    voterCount = MAX_VOTERS;
}

void displayCandidates() {
    printf("Candidates:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int findVoterIndex(char* id) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].voterID, id) == 0) {
            return i;
        }
    }
    return -1;
}

int getVote() {
    int choice;
    printf("Please enter candidate number (1 to %d): ", candidateCount);
    
    while (1) {
        scanf("%d", &choice);
        if (choice >= 1 && choice <= candidateCount) {
            break;
        } else {
            printf("Invalid choice. Please choose again (1 to %d): ", candidateCount);
        }
    }
    
    return choice - 1; // index in array
}

void castVote(char* voterID) {
    int voterIndex = findVoterIndex(voterID);
    
    if (voterIndex == -1) {
        printf("Voter ID not found.\n");
        return;
    }
    
    if (voters[voterIndex].hasVoted) {
        printf("You have already voted!\n");
        return;
    }
    
    displayCandidates();
    int candidateIndex = getVote();
    candidates[candidateIndex].votes++;
    voters[voterIndex].hasVoted = 1;
    
    printf("Thank you for voting, %s!\n", voterID);
}

void displayResults() {
    printf("\nVoting Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    initializeCandidates();
    initializeVoters();
    
    char voterID[10];
    
    printf("Welcome to the Electronic Voting System!\n");
    printf("Enter your Voter ID (e.g., VOTER1): ");
    
    scanf("%s", voterID);
    
    while (1) {
        castVote(voterID);
        
        char continueVoting;
        printf("Would you like to cast another vote? (y/n): ");
        scanf(" %c", &continueVoting);
        
        if (continueVoting != 'y') {
            break;
        }
    }
    
    displayResults();
    
    return 0;
}