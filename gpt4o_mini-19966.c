//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int id;
    char name[50];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int candidateCount = 0;
int voterCount = 0;

void initializeCandidates() {
    strcpy(candidates[0].name, "Zara Nova");
    strcpy(candidates[1].name, "Liam Alpha");
    strcpy(candidates[2].name, "Evelyn Echo");
    
    candidateCount = 3;
    
    for (int i = 0; i < candidateCount; i++) {
        candidates[i].votes = 0;
    }
}

void addVoter(const char* name) {
    voters[voterCount].id = voterCount + 1;
    strcpy(voters[voterCount].name, name);
    voters[voterCount].hasVoted = 0;
    voterCount++;
}

void displayCandidates() {
    printf("\nAvailable Candidates for Election:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    printf("Enter the candidate number to vote for or 0 to exit:\n");
}

int vote(int voterID) {
    int candidateNumber;
    printf("\nVoter ID %d, cast your vote: ", voterID);
    scanf("%d", &candidateNumber);

    if (candidateNumber < 0 || candidateNumber > candidateCount) {
        printf("Invalid candidate number! Please try again.\n");
        return -1;
    }

    if (candidateNumber == 0) {
        return 0; // Voter chose to exit voting
    }

    if (voters[voterID - 1].hasVoted) {
        printf("You have already voted! Thank you.\n");
        return -1; // Voter has already voted
    }

    candidates[candidateNumber - 1].votes++;
    voters[voterID - 1].hasVoted = 1;
    printf("Thank you for voting for %s!\n", candidates[candidateNumber - 1].name);
    return 1; // Successful vote
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    initializeCandidates();
    
    char voterName[50];
    int choice;

    printf("Welcome to the Futuristic Electronic Voting System!\n");

    while (1) {
        printf("\n1. Register as a voter\n2. Vote\n3. View Results\n4. Exit\n");
        printf("Please choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (voterCount < MAX_VOTERS) {
                    printf("Enter your name to register: ");
                    scanf("%s", voterName);
                    addVoter(voterName);
                    printf("Voter %s registered successfully!\n", voterName);
                } else {
                    printf("Voter registration full! Can't add more voters.\n");
                }
                break;

            case 2:
                if (voterCount == 0) {
                    printf("No registered voters. Please register before voting.\n");
                } else {
                    displayCandidates();
                    for (int i = 0; i < voterCount; i++) {
                        if (!voters[i].hasVoted) {
                            int result = vote(voters[i].id);
                            if (result == 0) {
                                break; // Voter chose to exit voting
                            }
                        }
                    }
                }
                break;

            case 3:
                displayResults();
                break;

            case 4:
                printf("Thank you for using the Voting System. Goodbye!\n");
                exit(0);
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}