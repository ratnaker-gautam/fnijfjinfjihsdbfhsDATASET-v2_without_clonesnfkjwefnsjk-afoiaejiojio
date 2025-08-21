//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define PIN_LENGTH 4

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    char pin[PIN_LENGTH + 1];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int voterCount = 0;

void initializeCandidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "David");
    strcpy(candidates[4].name, "Eve");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void registerVoter() {
    if (voterCount >= MAX_VOTERS) {
        printf("Maximum number of voters reached. Cannot register.\n");
        return;
    }
    printf("Enter voter's name: ");
    scanf("%s", voters[voterCount].name);
    printf("Set a 4-digit PIN for %s: ", voters[voterCount].name);
    scanf("%s", voters[voterCount].pin);
    voters[voterCount].hasVoted = 0;
    voterCount++;
    printf("Voter registered successfully!\n");
}

int verifyVoter(char *name, char *pin) {
    for (int i = 0; i < voterCount; i++) {
        if (strcmp(voters[i].name, name) == 0 && strcmp(voters[i].pin, pin) == 0) {
            return i;
        }
    }
    return -1;
}

void castVote(int voterIndex) {
    if (voters[voterIndex].hasVoted) {
        printf("%s, you have already voted!\n", voters[voterIndex].name);
        return;
    }

    printf("Candidates:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    
    int choice;
    printf("Enter the number of the candidate you want to vote for: ");
    scanf("%d", &choice);
    
    if (choice < 1 || choice > MAX_CANDIDATES) {
        printf("Invalid choice. Vote not counted.\n");
        return;
    }
    
    candidates[choice - 1].votes++;
    voters[voterIndex].hasVoted = 1;
    printf("Thank you for voting, %s!\n", voters[voterIndex].name);
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int choice, voterIndex;
    char name[50], pin[PIN_LENGTH + 1];

    initializeCandidates();

    do {
        printf("\nWelcome to the Electronic Voting System!\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerVoter();
                break;
            case 2:
                printf("Enter your name: ");
                scanf("%s", name);
                printf("Enter your PIN: ");
                scanf("%s", pin);
                
                voterIndex = verifyVoter(name, pin);
                if (voterIndex != -1) {
                    castVote(voterIndex);
                } else {
                    printf("Invalid credentials. Please register or check your input.\n");
                }
                break;
            case 3:
                displayResults();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid option! Please choose again.\n");
        }
    } while (choice != 4);
    
    return 0;
}