//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: intelligent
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
    char voterId[10];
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
    strcpy(candidates[4].name, "Eve");
    candidateCount = 5;
}

void registerVoter() {
    if (voterCount >= MAX_VOTERS) {
        printf("Maximum voters reached, cannot register more voters!\n");
        return;
    }
    
    printf("Enter voter ID: ");
    scanf("%s", voters[voterCount].voterId);
    voters[voterCount].hasVoted = 0;
    voterCount++;
    printf("Voter registered successfully!\n");
}

int findVoter(char *voterId) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].voterId, voterId) == 0) {
            return i; // Voter index
        }
    }
    return -1; // Voter not found
}

void castVote() {
    char voterId[10];
    printf("Enter voter ID: ");
    scanf("%s", voterId);
    
    int voterIndex = findVoter(voterId);
    if (voterIndex == -1) {
        printf("Voter not found! Please register first.\n");
        return;
    }
    
    if (voters[voterIndex].hasVoted) {
        printf("This voter has already voted!\n");
        return;
    }

    printf("Candidates:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }

    int vote;
    printf("Enter the candidate number you want to vote for: ");
    scanf("%d", &vote);
    
    if (vote < 1 || vote > candidateCount) {
        printf("Invalid candidate number!\n");
        return;
    }

    candidates[vote - 1].votes++;
    voters[voterIndex].hasVoted = 1;
    printf("Vote casted for %s successfully!\n", candidates[vote - 1].name);
}

void displayResults() {
    printf("\nVoting Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int choice;

    initializeCandidates();

    do {
        printf("\nElectronic Voting System\n");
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
                printf("Exiting the program...\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 4);

    return 0;
}