//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: optimized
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

void initializeCandidates(Candidate candidates[]) {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Ethan");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void displayCandidates(Candidate candidates[]) {
    printf("Available candidates:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int castVote(Candidate candidates[], Voter voters[], int voterCount) {
    char voterID[10];
    int candidateChoice;

    printf("Enter your voter ID: ");
    scanf("%s", voterID);

    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            if (voters[i].hasVoted) {
                printf("You have already voted!\n");
                return 0;
            } else {
                voters[i].hasVoted = 1;
                break;
            }
        }
    }

    displayCandidates(candidates);
    printf("Choose a candidate (1-%d): ", MAX_CANDIDATES);
    scanf("%d", &candidateChoice);

    if (candidateChoice < 1 || candidateChoice > MAX_CANDIDATES) {
        printf("Invalid choice! Please try again.\n");
        return -1;
    }

    candidates[candidateChoice - 1].votes++;
    printf("Vote casted successfully for %s!\n", candidates[candidateChoice - 1].name);
    return 0;
}

void displayResults(Candidate candidates[]) {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void initializeVoters(Voter voters[], int voterCount) {
    for (int i = 0; i < voterCount; i++) {
        sprintf(voters[i].voterID, "Voter%d", i + 1);
        voters[i].hasVoted = 0;
    }
}

int main() {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int voterCount = 10; // Example: simulating 10 voters

    initializeCandidates(candidates);
    initializeVoters(voters, voterCount);

    int choice;
    while (1) {
        printf("\nElectronic Voting System\n");
        printf("1. Cast Vote\n");
        printf("2. View Results\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (castVote(candidates, voters, voterCount) == -1) {
                    continue; // Retry casting vote after invalid input
                }
                break;

            case 2:
                displayResults(candidates);
                break;

            case 3:
                printf("Exiting the voting system.\n");
                exit(0);

            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    
    return 0;
}