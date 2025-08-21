//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char voterID[NAME_LENGTH];
    int hasVoted; // 1 if has voted, 0 if not
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalVoters = 0, totalCandidates = 3;

void initializeCandidates() {
    strcpy(candidates[0].name, "Romeo");
    strcpy(candidates[1].name, "Juliet");
    strcpy(candidates[2].name, "Eros");
    for(int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void initializeVoters() {
    for(int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].voterID, "");
        voters[i].hasVoted = 0;
    }
}

void romanticElegance() {
    printf("\nWelcome to the Symphony of Love Voting System!\n");
    printf("Unveiling the champions of affection...\n\n");
}

void displayCandidates() {
    printf("Candidates:\n");
    for(int i = 0; i < totalCandidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    printf("Choose wisely, for love is a game of hearts!\n");
}

int isVoterRegistered(char* id) {
    for(int i = 0; i < totalVoters; i++) {
        if(strcmp(voters[i].voterID, id) == 0) {
            return 1;
        }
    }
    return 0;
}

void registerVoter(char* id) {
    if (totalVoters < MAX_VOTERS) {
        strcpy(voters[totalVoters].voterID, id);
        voters[totalVoters].hasVoted = 0;
        totalVoters++;
        printf("Ah, your name will be remembered in the annals of love...\n");
    } else {
        printf("The list of love has no more room...\n");
    }
}

void castVote() {
    char voterID[NAME_LENGTH];
    int candidateIndex;

    printf("Enter your Voter ID: ");
    scanf("%s", voterID);
    
    if (!isVoterRegistered(voterID)) {
        printf("Alas! You are not registered. Please grace us with your name first...\n");
        registerVoter(voterID);
        return;
    }

    for(int i = 0; i < totalVoters; i++) {
        if(strcmp(voters[i].voterID, voterID) == 0) {
            if(voters[i].hasVoted) {
                printf("You have already cast your vote, my dear!\n");
                return;
            }
        }
    }

    displayCandidates();
    printf("Select your beloved candidate (1-%d): ", totalCandidates);
    scanf("%d", &candidateIndex);

    if (candidateIndex < 1 || candidateIndex > totalCandidates) {
        printf("A choice not within the realm of love...\n");
        return;
    }

    candidates[candidateIndex - 1].votes++;
    
    for(int i = 0; i < totalVoters; i++) {
        if(strcmp(voters[i].voterID, voterID) == 0) {
            voters[i].hasVoted = 1;
            break;
        }
    }
    
    printf("Your heart's desire has been recorded, thank you for sharing your love!\n");
}

void tallyVotes() {
    printf("\nTallying up the votes in the garden of love...\n");
    for(int i = 0; i < totalCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int choice;

    initializeCandidates();
    initializeVoters();
    
    romanticElegance();

    do {
        printf("\nMenu:\n");
        printf("1. Cast Vote\n");
        printf("2. Tally Votes\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                castVote();
                break;
            case 2:
                tallyVotes();
                break;
            case 3:
                printf("Farewell, sweet soul. Until we meet again...\n");
                break;
            default:
                printf("A choice not found in the book of love!\n");
                break;
        }
    } while (choice != 3);

    return 0;
}