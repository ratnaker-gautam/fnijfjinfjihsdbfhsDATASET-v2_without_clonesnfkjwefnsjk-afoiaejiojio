//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define VOTER_LIMIT 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int voterID;
    int hasVoted; // 0 = No, 1 = Yes
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[VOTER_LIMIT];
int totalVoters = 0;
int totalCandidates = 0;

void addCandidate(char* name) {
    if (totalCandidates < MAX_CANDIDATES) {
        strcpy(candidates[totalCandidates].name, name);
        candidates[totalCandidates].votes = 0;
        totalCandidates++;
    } else {
        printf("Maximum candidate limit reached!\n");
    }
}

void initializeVoters() {
    for (int i = 0; i < VOTER_LIMIT; i++) {
        voters[i].voterID = i + 1;
        voters[i].hasVoted = 0;
    }
}

void displayCandidates() {
    printf("Candidates:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%d: %s\n", i + 1, candidates[i].name);
    }
}

void castVote() {
    int voterID;
    
    printf("Enter your voter ID (1 to %d): ", VOTER_LIMIT);
    scanf("%d", &voterID);
    
    if (voterID < 1 || voterID > VOTER_LIMIT) {
        printf("Invalid voter ID!\n");
        return;
    }
    
    if (voters[voterID - 1].hasVoted) {
        printf("You have already voted!\n");
        return;
    }

    displayCandidates();

    int vote;
    printf("Select candidate (1 to %d): ", totalCandidates);
    scanf("%d", &vote);

    if (vote < 1 || vote > totalCandidates) {
        printf("Invalid vote!\n");
        return;
    }

    candidates[vote - 1].votes++;
    voters[voterID - 1].hasVoted = 1;

    printf("Vote casted for %s successfully!\n", candidates[vote - 1].name);
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    initializeVoters();

    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");
    addCandidate("Diana");
    addCandidate("Edward");

    int choice;
    do {
        printf("\nElectronic Voting System\n");
        printf("1. Cast Vote\n");
        printf("2. Display Results\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                castVote();
                break;
            case 2:
                displayResults();
                break;
            case 3:
                printf("Exiting the voting system. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 3);
    
    return 0;
}