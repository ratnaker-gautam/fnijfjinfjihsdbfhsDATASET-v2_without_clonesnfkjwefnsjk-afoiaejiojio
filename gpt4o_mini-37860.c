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
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalVoters = 0, totalVotes = 0;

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

void displayCandidates() {
    printf("\nCandidates:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int isVoterRegistered(const char *voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            return 1;  // Voter is registered
        }
    }
    return 0;  // Voter is not registered
}

void registerVoter() {
    if (totalVoters >= MAX_VOTERS) {
        printf("Voter registration full. Cannot register more voters.\n");
        return;
    }
    
    char voterID[10];
    printf("Enter voter ID to register: ");
    scanf("%s", voterID);

    if (isVoterRegistered(voterID)) {
        printf("Voter ID already registered.\n");
        return;
    }

    strcpy(voters[totalVoters++].voterID, voterID);
    printf("Voter ID %s registered successfully!\n", voterID);
}

void castVote() {
    if (totalVotes >= totalVoters) {
        printf("All registered voters have already voted.\n");
        return;
    }
    
    char voterID[10];
    printf("Enter your voter ID: ");
    scanf("%s", voterID);

    if (!isVoterRegistered(voterID)) {
        printf("Voter ID not registered. Please register first.\n");
        return;
    }

    int choice;
    displayCandidates();
    printf("Select a candidate (1-%d): ", MAX_CANDIDATES);
    scanf("%d", &choice);

    if (choice < 1 || choice > MAX_CANDIDATES) {
        printf("Invalid choice! Please try again.\n");
        return;
    }

    candidates[choice - 1].votes++;
    totalVotes++;
    printf("Vote cast for %s! Thank you!\n", candidates[choice - 1].name);
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int option;
    initializeCandidates();

    do {
        printf("\nElectronic Voting System\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);

        switch (option) {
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
                printf("Exiting the voting system.\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (option != 4);

    return 0;
}