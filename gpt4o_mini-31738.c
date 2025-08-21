//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: automated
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
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalVoters = 0;
int totalCandidates = 0;

void initializeVoters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].hasVoted = 0;
    }
}

void addCandidate(const char* name) {
    if (totalCandidates < MAX_CANDIDATES) {
        strcpy(candidates[totalCandidates].name, name);
        candidates[totalCandidates].votes = 0;
        totalCandidates++;
    } else {
        printf("Cannot add more candidates!\n");
    }
}

void displayCandidates() {
    printf("\nCandidates:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%d: %s\n", i + 1, candidates[i].name);
    }
}

int findCandidateIndex(int candidateNumber) {
    if (candidateNumber < 1 || candidateNumber > totalCandidates) {
        return -1;
    }
    return candidateNumber - 1;
}

void castVote(const char* voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            if (voters[i].hasVoted) {
                printf("You have already voted!\n");
                return;
            } else {
                int candidateNumber;
                printf("Enter candidate number to vote for: ");
                scanf("%d", &candidateNumber);

                int candidateIndex = findCandidateIndex(candidateNumber);
                if (candidateIndex != -1) {
                    candidates[candidateIndex].votes++;
                    voters[i].hasVoted = 1;
                    printf("Vote casted for %s\n", candidates[candidateIndex].name);
                } else {
                    printf("Invalid candidate number!\n");
                }
                return;
            }
        }
    }
    printf("Voter ID not found!\n");
}

void registerVoter() {
    if (totalVoters >= MAX_VOTERS) {
        printf("Voter registration limit reached!\n");
        return;
    }
    printf("Enter Voter ID: ");
    scanf("%s", voters[totalVoters].voterID);
    voters[totalVoters].hasVoted = 0;
    totalVoters++;
    printf("Voter registered successfully!\n");
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int choice;
    char voterID[20];

    // Initialize the voters
    initializeVoters();

    // Add candidates
    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");
    addCandidate("Diana");
    addCandidate("Ethan");

    do {
        printf("\n--- Electronic Voting System ---\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Candidates\n");
        printf("4. Display Results\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerVoter();
                break;
            case 2:
                printf("Enter your Voter ID: ");
                scanf("%s", voterID);
                castVote(voterID);
                break;
            case 3:
                displayCandidates();
                break;
            case 4:
                displayResults();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}