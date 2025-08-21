//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: careful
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
    char voterID[20];
    int hasVoted; // 0 for no, 1 for yes
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalVoters = 0;

void initializeCandidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Eve");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void displayCandidates() {
    printf("Candidates:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int findVoter(char* voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            return i; // voter found
        }
    }
    return -1; // voter not found
}

void castVote() {
    char voterID[20];
    
    printf("Enter your Voter ID: ");
    scanf("%s", voterID);
    
    int voterIndex = findVoter(voterID);

    if (voterIndex != -1) {
        if (voters[voterIndex].hasVoted) {
            printf("You've already voted!\n");
            return;
        }
    } else {
        if (totalVoters >= MAX_VOTERS) {
            printf("Voter registration full!\n");
            return;
        }
        strcpy(voters[totalVoters].voterID, voterID);
        voters[totalVoters].hasVoted = 0;
        voterIndex = totalVoters;
        totalVoters++;
    }

    displayCandidates();
    int choice;
    printf("Enter the number of the candidate you want to vote for: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > MAX_CANDIDATES) {
        printf("Invalid choice, vote not counted.\n");
        return;
    }

    candidates[choice - 1].votes++;
    voters[voterIndex].hasVoted = 1;
    printf("Vote cast successfully for %s!\n", candidates[choice - 1].name);
}

void displayResults() {
    printf("Voting Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int option;

    initializeCandidates();

    while (1) {
        printf("\n--- Electronic Voting System ---\n");
        printf("1. Cast Vote\n");
        printf("2. Display Results\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                castVote();
                break;
            case 2:
                displayResults();
                break;
            case 3:
                printf("Exiting the system. Thank you for participating!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}