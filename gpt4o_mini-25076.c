//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: unmistakable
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

void initializeCandidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Edward");
    
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void registerVoter(const char *voterID) {
    if (totalVoters < MAX_VOTERS) {
        strcpy(voters[totalVoters].voterID, voterID);
        voters[totalVoters].hasVoted = 0;
        totalVoters++;
    } else {
        printf("Voter registration limit reached!\n");
    }
}

int voterHasVoted(const char *voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            return voters[i].hasVoted;
        }
    }
    return -1;
}

void castVote(const char *voterID, int candidateIndex) {
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            if (voters[i].hasVoted == 0) {
                candidates[candidateIndex].votes++;
                voters[i].hasVoted = 1;
                printf("Vote casted successfully for %s!\n", candidates[candidateIndex].name);
            } else {
                printf("Error: Voter %s has already voted!\n", voterID);
            }
            return;
        }
    }
    printf("Error: Voter ID %s not found!\n", voterID);
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void mainMenu() {
    while (1) {
        printf("\n--- Electronic Voting System ---\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Select an option: ");

        int option;
        scanf("%d", &option);

        if (option == 4) {
            printf("Exiting the voting system.\n");
            break;
        }

        switch (option) {
            case 1: {
                char voterID[20];
                printf("Enter Voter ID: ");
                scanf("%s", voterID);
                registerVoter(voterID);
                break;
            }
            case 2: {
                char voterID[20];
                int candidateIndex;
                printf("Enter Voter ID: ");
                scanf("%s", voterID);
                printf("Select Candidate (0: Alice, 1: Bob, 2: Charlie, 3: Diana, 4: Edward): ");
                scanf("%d", &candidateIndex);
                if (candidateIndex >= 0 && candidateIndex < MAX_CANDIDATES) {
                    castVote(voterID, candidateIndex);
                } else {
                    printf("Invalid candidate selection!\n");
                }
                break;
            }
            case 3:
                displayResults();
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
}

int main() {
    initializeCandidates();
    mainMenu();
    return 0;
}