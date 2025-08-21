//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 5

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int voterCount = 0;

void initializeCandidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Eve");
    
    for(int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void addVoter(const char* name) {
    strcpy(voters[voterCount].name, name);
    voters[voterCount].hasVoted = 0;
    voterCount++;
}

int findVoter(const char* name) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void castVote(int voterIndex, int candidateIndex) {
    if (voterIndex < 0 || voterIndex >= voterCount) {
        printf("Invalid voter!\n");
        return;
    }
    if (voters[voterIndex].hasVoted) {
        printf("You have already voted!\n");
        return;
    }

    voters[voterIndex].hasVoted = 1;
    candidates[candidateIndex].votes++;
    printf("Thank you %s! You have voted for %s.\n", voters[voterIndex].name, candidates[candidateIndex].name);
}

void displayResults() {
    printf("\nVoting Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s received %d votes.\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int choice;
    char voterName[50];

    // Initialize candidates
    initializeCandidates();

    // Main voting loop
    while(1) {
        printf("\n--- Electronic Voting System ---\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: {
                printf("Enter voter name: ");
                scanf("%s", voterName);
                if (findVoter(voterName) >= 0) {
                    printf("Voter is already registered!\n");
                } else {
                    addVoter(voterName);
                    printf("Voter %s registered successfully!\n", voterName);
                }
                break;
            }
            case 2: {
                printf("Enter your name: ");
                scanf("%s", voterName);
                int voterIndex = findVoter(voterName);
                if (voterIndex < 0) {
                    printf("Voter not found!\n");
                    break;
                }

                printf("Choose a candidate to vote for:\n");
                for (int i = 0; i < MAX_CANDIDATES; i++) {
                    printf("%d. %s\n", i + 1, candidates[i].name);
                }
                int candidateChoice;
                printf("Enter candidate number: ");
                scanf("%d", &candidateChoice);
                if (candidateChoice >= 1 && candidateChoice <= MAX_CANDIDATES) {
                    castVote(voterIndex, candidateChoice - 1);
                } else {
                    printf("Invalid candidate number!\n");
                }
                break;
            }
            case 3: {
                displayResults();
                break;
            }
            case 4: {
                printf("Exiting the voting system. Goodbye!\n");
                exit(0);
            }
            default: {
                printf("Invalid option, please try again.\n");
                break;
            }
        }
    }
    return 0;
}