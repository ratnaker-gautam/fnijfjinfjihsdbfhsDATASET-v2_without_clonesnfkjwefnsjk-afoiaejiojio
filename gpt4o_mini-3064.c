//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int candidateCount = 0;
int voterCount = 0;

void addCandidate(const char* name) {
    strncpy(candidates[candidateCount].name, name, MAX_NAME_LENGTH);
    candidates[candidateCount].votes = 0;
    candidateCount++;
}

void registerVoter(const char* name) {
    strncpy(voters[voterCount].name, name, MAX_NAME_LENGTH);
    voters[voterCount].id = voterCount + 1;
    voters[voterCount].hasVoted = 0;
    voterCount++;
}

void castVote(int voterId, int candidateIndex) {
    if (voterId < 1 || voterId > voterCount) {
        printf("Invalid voter ID!\n");
        return;
    }
    
    if (voters[voterId - 1].hasVoted) {
        printf("Voter has already voted!\n");
        return;
    }

    if (candidateIndex < 0 || candidateIndex >= candidateCount) {
        printf("Invalid candidate index!\n");
        return;
    }

    candidates[candidateIndex].votes++;
    voters[voterId - 1].hasVoted = 1;
    printf("Vote cast successfully for %s by voter %s\n",
           candidates[candidateIndex].name, voters[voterId - 1].name);
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void showVotingMenu() {
    printf("\nVoting Menu:\n");
    for (int i = 0; i < candidateCount; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int main() {
    char command[100];

    // Adding candidates
    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");

    // Registering voters
    registerVoter("Voter1");
    registerVoter("Voter2");
    registerVoter("Voter3");

    while (1) {
        printf("\nEnter command (vote, results, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        if (strcmp(command, "vote") == 0) {
            int voterId, candidateIndex;
            printf("Enter your voter ID (1-%d): ", voterCount);
            scanf("%d", &voterId);
            printf("Choose candidate number (1-%d): ", candidateCount);
            scanf("%d", &candidateIndex);
            castVote(voterId, candidateIndex - 1);
            while (getchar() != '\n');  // Clear input buffer
        } else if (strcmp(command, "results") == 0) {
            displayResults();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the voting system. Thank you!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}