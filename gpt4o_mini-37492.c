//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char name[NAME_LENGTH];
    int hasVoted; // 1 if voted, 0 if not
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int candidateCount = 0;
int voterCount = 0;

void initializeCandidates() {
    strcpy(candidates[0].name, "Alice");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Bob");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Charlie");
    candidates[2].votes = 0;
    strcpy(candidates[3].name, "David");
    candidates[3].votes = 0;
    strcpy(candidates[4].name, "Eve");
    candidates[4].votes = 0;
    candidateCount = 5; // Total candidates
}

void displayCandidates() {
    printf("Candidates:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%d: %s\n", i+1, candidates[i].name);
    }
}

int registerVoter() {
    if (voterCount >= MAX_VOTERS) {
        printf("Voter registration limit reached!\n");
        return -1;
    }
    
    printf("Enter your name: ");
    scanf("%s", voters[voterCount].name);
    voters[voterCount].hasVoted = 0; // Set hasVoted to false
    voterCount++;
    printf("Registered successfully!\n");
    return voterCount - 1; // Return voter index
}

void vote(int voterIndex) {
    if (voters[voterIndex].hasVoted) {
        printf("You have already voted!\n");
        return;
    }
    displayCandidates();
    printf("Select candidate by number: ");
    int choice;
    scanf("%d", &choice);
    
    if (choice < 1 || choice > candidateCount) {
        printf("Invalid choice!\n");
        return;
    }
    
    candidates[choice - 1].votes++;
    voters[voterIndex].hasVoted = 1; // Mark voter as having voted
    printf("Vote cast successfully for %s!\n", candidates[choice - 1].name);
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int exit = 0;
    initializeCandidates();

    while (!exit) {
        printf("\nElectronic Voting System\n");
        printf("1. Register Voter\n");
        printf("2. Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        
        int option;
        scanf("%d", &option);
        
        switch (option) {
            case 1: {
                registerVoter();
                break;
            }
            case 2: {
                printf("Enter your name to vote: ");
                char name[NAME_LENGTH];
                scanf("%s", name);
                int voterIndex = -1;

                for (int i = 0; i < voterCount; i++) {
                    if (strcmp(voters[i].name, name) == 0) {
                        voterIndex = i;
                        break;
                    }
                }

                if (voterIndex != -1) {
                    vote(voterIndex);
                } else {
                    printf("You are not registered!\n");
                }
                break;
            }
            case 3: {
                displayResults();
                break;
            }
            case 4: {
                exit = 1;
                printf("Exiting the system. Thank you!\n");
                break;
            }
            default: {
                printf("Invalid option, please try again.\n");
            }
        }
    }
    return 0;
}