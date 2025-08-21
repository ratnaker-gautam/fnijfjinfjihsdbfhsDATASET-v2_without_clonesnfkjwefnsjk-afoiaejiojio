//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    Candidate candidates[MAX_CANDIDATES];
    int candidateCount;
    int totalVotes;
} Election;

void initializeElection(Election *election) {
    election->candidateCount = 0;
    election->totalVotes = 0;
}

void addCandidate(Election *election, const char *name) {
    if (election->candidateCount >= MAX_CANDIDATES) {
        printf("Cannot add more candidates!\n");
        return;
    }
    strcpy(election->candidates[election->candidateCount].name, name);
    election->candidates[election->candidateCount].votes = 0;
    election->candidateCount++;
}

void castVote(Election *election, int candidateIndex) {
    if (candidateIndex < 0 || candidateIndex >= election->candidateCount) {
        printf("Invalid candidate index!\n");
        return;
    }
    election->candidates[candidateIndex].votes++;
    election->totalVotes++;
}

void displayResults(const Election *election) {
    printf("\nElection Results:\n");
    for (int i = 0; i < election->candidateCount; i++) {
        float percentage = 0;
        if (election->totalVotes > 0) {
            percentage = (float)election->candidates[i].votes / election->totalVotes * 100;
        }
        printf("%s: %d votes (%.2f%%)\n", election->candidates[i].name, election->candidates[i].votes, percentage);
    }
}

int main() {
    Election election;
    initializeElection(&election);

    printf("Welcome to the Electronic Voting System!\n");

    // Adding candidates
    addCandidate(&election, "Alice");
    addCandidate(&election, "Bob");
    addCandidate(&election, "Charlie");

    int choice;
    do {
        printf("\nMenu:\n");
        printf("1. Cast Vote\n");
        printf("2. Display Results\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                int candidateIndex;
                printf("Select candidate by index (0 for Alice, 1 for Bob, 2 for Charlie): ");
                scanf("%d", &candidateIndex);
                castVote(&election, candidateIndex);
                break;
            }
            case 2:
                displayResults(&election);
                break;
            case 3:
                printf("Exiting the voting system.\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    } while (choice != 3);

    return 0;
}