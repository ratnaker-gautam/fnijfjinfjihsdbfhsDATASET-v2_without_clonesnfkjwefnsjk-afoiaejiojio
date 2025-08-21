//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 5

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int voterID;
    int voted; // 0 if not voted, 1 if voted
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalCandidates = 0;
int totalVoters = 0;

void initializeCandidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Edward");
    totalCandidates = 5;

    for (int i = 0; i < totalCandidates; i++) {
        candidates[i].votes = 0;
    }
}

void registerVoter(int voterID) {
    if (totalVoters < MAX_VOTERS) {
        voters[totalVoters].voterID = voterID;
        voters[totalVoters].voted = 0;
        totalVoters++;
        printf("Voter ID %d registered successfully!\n", voterID);
    } else {
        printf("Voter registration limit reached!\n");
    }
}

int hasVoted(int voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (voters[i].voterID == voterID) {
            return voters[i].voted;
        }
    }
    return -1; // Not found
}

void castVote(int voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (voters[i].voterID == voterID) {
            if (voters[i].voted == 0) {
                printf("Candidates:\n");
                for (int j = 0; j < totalCandidates; j++) {
                    printf("%d: %s\n", j + 1, candidates[j].name);
                }
                printf("Enter the candidate number to vote for: ");
                int choice;
                scanf("%d", &choice);
                if (choice > 0 && choice <= totalCandidates) {
                    candidates[choice - 1].votes++;
                    voters[i].voted = 1;
                    printf("Vote cast successfully for %s!\n", candidates[choice - 1].name);
                } else {
                    printf("Invalid choice!\n");
                }
            } else {
                printf("Voter ID %d has already voted!\n", voterID);
            }
            return;
        }
    }
    printf("Voter ID %d not registered!\n", voterID);
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int choice;
    int voterID;

    initializeCandidates();

    while (1) {
        printf("\n----- Electronic Voting System -----\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your Voter ID: ");
                scanf("%d", &voterID);
                registerVoter(voterID);
                break;
            case 2:
                printf("Enter your Voter ID: ");
                scanf("%d", &voterID);
                castVote(voterID);
                break;
            case 3:
                displayResults();
                break;
            case 4:
                printf("Exiting the voting system.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}