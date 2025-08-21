//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 5

typedef struct {
    char name[50];
    int voteCount;
} Candidate;

typedef struct {
    char voterID[10];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalVoters = 0;

void initializeCandidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Ethan");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].voteCount = 0;
    }
}

void registerVoter() {
    if (totalVoters >= MAX_VOTERS) {
        printf("Voter registration is full.\n");
        return;
    }
    
    char voterID[10];
    printf("Enter your voter ID: ");
    scanf("%s", voterID);
    
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            printf("This voter ID is already registered.\n");
            return;
        }
    }
    
    strcpy(voters[totalVoters].voterID, voterID);
    voters[totalVoters].hasVoted = 0;
    totalVoters++;
    printf("You've been registered successfully!\n");
}

void castVote() {
    char voterID[10];
    printf("Enter your voter ID: ");
    scanf("%s", voterID);

    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            if (voters[i].hasVoted) {
                printf("You have already voted!\n");
                return;
            }

            printf("Choose a candidate by number:\n");
            for (int j = 0; j < MAX_CANDIDATES; j++) {
                printf("%d. %s\n", j + 1, candidates[j].name);
            }
            int choice;
            printf("Your choice: ");
            scanf("%d", &choice);

            if (choice < 1 || choice > MAX_CANDIDATES) {
                printf("Invalid choice, please try again!\n");
                return;
            }

            candidates[choice - 1].voteCount++;
            voters[i].hasVoted = 1;
            printf("Thank you for voting!\n");
            return;
        }
    }
    printf("Voter ID not found. Please register first!\n");
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].voteCount);
    }
}

int main() {
    int choice;

    initializeCandidates();

    while (1) {
        printf("\n----- Electronic Voting System -----\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerVoter();
                break;
            case 2:
                castVote();
                break;
            case 3:
                displayResults();
                break;
            case 4:
                printf("Exiting the system. Thank you for participating!\n");
                exit(0);
            default:
                printf("Invalid option, please choose again!\n");
        }
    }
    
    return 0;
}