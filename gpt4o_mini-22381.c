//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define VOTER_ID_LENGTH 10

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char id[VOTER_ID_LENGTH];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalVoters;

void initializeCandidates() {
    const char *candidateNames[MAX_CANDIDATES] = {
        "Alice Johnson",
        "Bob Smith",
        "Carol Taylor",
        "David Brown",
        "Eve Davis"
    };

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, candidateNames[i]);
        candidates[i].votes = 0;
    }
}

void initializeVoters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        snprintf(voters[i].id, VOTER_ID_LENGTH, "Voter%d", i + 1);
        voters[i].hasVoted = 0;
    }
    totalVoters = MAX_VOTERS;
}

void displayCandidates() {
    printf("Candidates List:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int castVote(char* voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].id, voterID) == 0) {
            if (voters[i].hasVoted) {
                printf("Error: Voter %s has already voted!\n", voterID);
                return -1; // Already voted
            }
            printf("Enter the candidate number (1 to %d) for your vote: ", MAX_CANDIDATES);
            int vote;
            scanf("%d", &vote);
            if (vote < 1 || vote > MAX_CANDIDATES) {
                printf("Invalid candidate number!\n");
                return -1; // Invalid vote
            }
            candidates[vote - 1].votes++;
            voters[i].hasVoted = 1;
            printf("Vote cast successfully for %s!\n", candidates[vote - 1].name);
            return 0; // Vote cast successfully
        }
    }
    printf("Error: Voter ID not found!\n");
    return -1; // Voter not found
}

void displayResults() {
    printf("\nVoting Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    initializeCandidates();
    initializeVoters();
    
    printf("Electronic Voting System\n");
    printf("=========================\n");
    
    while (1) {
        printf("\nMenu:\n");
        printf("1. Display Candidates\n");
        printf("2. Cast Vote\n");
        printf("3. Show Results\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayCandidates();
                break;
            case 2: {
                char voterID[VOTER_ID_LENGTH];
                printf("Enter your Voter ID: ");
                scanf("%s", voterID);
                castVote(voterID);
                break;
            }
            case 3:
                displayResults();
                break;
            case 4:
                printf("Exiting the voting system. Thank you for participating!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}