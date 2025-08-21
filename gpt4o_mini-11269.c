//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char voterID[MAX_NAME_LENGTH];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int candidateCount = 0;
int voterCount = 0;

void addCandidate(const char *name) {
    if (candidateCount < MAX_CANDIDATES) {
        strncpy(candidates[candidateCount].name, name, MAX_NAME_LENGTH);
        candidates[candidateCount].votes = 0;
        candidateCount++;
        printf("Candidate %s added!\n", name);
    } else {
        printf("Maximum number of candidates reached!\n");
    }
}

void registerVoter(const char *voterID) {
    if (voterCount < MAX_VOTERS) {
        strncpy(voters[voterCount].voterID, voterID, MAX_NAME_LENGTH);
        voters[voterCount].hasVoted = 0;
        voterCount++;
        printf("Voter %s registered!\n", voterID);
    } else {
        printf("Maximum number of voters reached!\n");
    }
}

int findVoter(const char *voterID) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            return i;
        }
    }
    return -1; // Voter not found
}

void castVote(const char *voterID, int candidateIndex) {
    int voterIndex = findVoter(voterID);
    if (voterIndex == -1) {
        printf("Voter ID not registered!\n");
        return;
    }
    if (voters[voterIndex].hasVoted) {
        printf("Voter %s has already voted!\n", voterID);
        return;
    }
    if (candidateIndex < 0 || candidateIndex >= candidateCount) {
        printf("Invalid candidate index!\n");
        return;
    }
    candidates[candidateIndex].votes++;
    voters[voterIndex].hasVoted = 1;
    printf("Vote casted for %s by voter %s!\n", candidates[candidateIndex].name, voterID);
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void electionProcedure() {
    int choice, candidateIndex;
    char voterID[MAX_NAME_LENGTH];

    while (1) {
        printf("\n--- Electronic Voting System Menu ---\n");
        printf("1. Cast Vote\n");
        printf("2. Show Results\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter Voter ID: ");
                scanf("%s", voterID);
                printf("Enter candidate number (0 to %d): ", candidateCount - 1);
                scanf("%d", &candidateIndex);
                castVote(voterID, candidateIndex);
                break;
            case 2:
                displayResults();
                break;
            case 3:
                printf("Exiting...\n");
                return;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    }
}

int main() {
    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");

    registerVoter("Voter1");
    registerVoter("Voter2");
    registerVoter("Voter3");

    electionProcedure();

    return 0;
}