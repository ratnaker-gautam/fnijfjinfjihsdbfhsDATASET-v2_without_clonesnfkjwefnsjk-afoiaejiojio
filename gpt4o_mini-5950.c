//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: inquisitive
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
    char voterId[20];
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalVotes = 0;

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

void showCandidates() {
    printf("\nAvailable Candidates:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int isVoterRegistered(const char *voterId) {
    for (int i = 0; i < totalVotes; i++) {
        if (strcmp(voters[i].voterId, voterId) == 0) {
            return 1; // Voter already registered
        }
    }
    return 0; // Voter not registered
}

void registerVoter(const char *voterId) {
    strcpy(voters[totalVotes++].voterId, voterId);
}

void castVote() {
    char voterId[20];
    
    printf("Enter your voter ID: ");
    scanf("%s", voterId);
    
    if (isVoterRegistered(voterId)) {
        printf("You have already voted!\n");
        return;
    } else {
        registerVoter(voterId);
    }

    showCandidates();

    int choice;
    printf("Select the candidate number (1-%d) to vote: ", MAX_CANDIDATES);
    scanf("%d", &choice);

    if (choice < 1 || choice > MAX_CANDIDATES) {
        printf("Invalid choice! Vote not counted.\n");
    } else {
        candidates[choice - 1].votes++;
        printf("Thank you for voting!\n");
    }
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
    printf("\nTotal votes cast: %d\n", totalVotes);
}

int main() {
    initializeCandidates();
    int choice;

    do {
        printf("\nElectronic Voting System\n");
        printf("1. Cast Vote\n");
        printf("2. Display Results\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                castVote();
                break;
            case 2:
                displayResults();
                break;
            case 3:
                printf("Exiting the system...\n");
                break;
            default:
                printf("Invalid option! Please choose again.\n");
        }
    } while (choice != 3);

    return 0;
}