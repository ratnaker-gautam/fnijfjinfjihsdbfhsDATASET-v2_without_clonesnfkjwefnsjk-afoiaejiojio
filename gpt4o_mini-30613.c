//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char voterId[10];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES] = {
    {"Alice", 0},
    {"Bob", 0},
    {"Charlie", 0},
    {"Diana", 0},
    {"Eli", 0}
};

Voter voters[MAX_VOTERS];
int voterCount = 0;

void initializeVoters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].voterId, "");
        voters[i].hasVoted = 0;
    }
}

int isVoterRegistered(const char* voterId) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].voterId, voterId) == 0) {
            return 1; // Voter already registered
        }
    }
    return 0; // Voter not registered
}

void registerVoter() {
    if (voterCount >= MAX_VOTERS) {
        printf("Maximum number of voters reached. Cannot register more voters.\n");
        return;
    }

    char voterId[10];
    printf("Enter Voter ID (max 9 characters): ");
    scanf("%s", voterId);

    if (isVoterRegistered(voterId)) {
        printf("This Voter ID is already registered. Try Again.\n");
        return;
    }

    strcpy(voters[voterCount].voterId, voterId);
    voters[voterCount].hasVoted = 0;
    voterCount++;
    printf("Voter registered successfully!\n");
}

int validateVote(const char* choice) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, choice) == 0) {
            return 1; // Valid choice
        }
    }
    return 0; // Invalid choice
}

void castVote() {
    char voterId[10];
    printf("Enter your Voter ID: ");
    scanf("%s", voterId);

    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].voterId, voterId) == 0) {
            if (voters[i].hasVoted) {
                printf("Error: You have already voted!\n");
                return;
            }

            char choice[MAX_NAME_LENGTH];
            printf("Enter your vote (candidate name): ");
            scanf("%s", choice);

            if (validateVote(choice)) {
                for (int j = 0; j < MAX_CANDIDATES; j++) {
                    if (strcmp(candidates[j].name, choice) == 0) {
                        candidates[j].votes++;
                        voters[i].hasVoted = 1;
                        printf("Vote cast successfully for %s!\n", choice);
                        return;
                    }
                }
            } else {
                printf("Invalid candidate name. Please try again.\n");
            }
            return;
        }
    }
    printf("No registration found for this Voter ID. Please register first.\n");
}

void displayResults() {
    printf("Election Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void mainMenu() {
    while (1) {
        printf("\nElectronic Voting System\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Choose an option: ");

        int choice;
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
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {
    initializeVoters();
    mainMenu();
    return 0;
}