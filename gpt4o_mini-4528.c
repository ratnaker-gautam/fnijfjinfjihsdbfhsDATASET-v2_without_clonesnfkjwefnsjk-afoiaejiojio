//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: protected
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
    int voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalCandidates = 0;
int totalVoters = 0;

void addCandidate(const char* name) {
    if (totalCandidates < MAX_CANDIDATES) {
        strcpy(candidates[totalCandidates].name, name);
        candidates[totalCandidates].votes = 0;
        totalCandidates++;
    } else {
        printf("Maximum number of candidates reached.\n");
    }
}

void printCandidates() {
    printf("Available Candidates:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int isVoterRegistered(const char* voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            return i; // voter found
        }
    }
    return -1; // voter not found
}

void registerVoter(const char* voterID) {
    if (totalVoters < MAX_VOTERS) {
        strcpy(voters[totalVoters].voterID, voterID);
        voters[totalVoters].voted = 0;
        totalVoters++;
    } else {
        printf("Maximum number of voters reached.\n");
    }
}

void vote(const char* voterID, int candidateIndex) {
    int voterIndex = isVoterRegistered(voterID);
    if (voterIndex == -1) {
        printf("Voter not registered. Please register first.\n");
        return;
    }
    
    if (voters[voterIndex].voted) {
        printf("You have already voted.\n");
        return;
    }

    if (candidateIndex < 0 || candidateIndex >= totalCandidates) {
        printf("Invalid candidate selection.\n");
        return;
    }

    // Record the vote
    candidates[candidateIndex].votes++;
    voters[voterIndex].voted = 1;
    printf("Thank you for voting for %s!\n", candidates[candidateIndex].name);
}

void displayResults() {
    printf("Voting Results:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    char command[100];
    char voterID[20];
    char candidateName[50];

    // Sample data for candidates
    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");
    addCandidate("David");
    addCandidate("Eve");

    while (1) {
        printf("\nElectronic Voting System\n");
        printf("1. Register Voter\n");
        printf("2. Vote\n");
        printf("3. Show Candidates\n");
        printf("4. Show Results\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        fgets(command, 100, stdin);
        int choice = atoi(command);

        switch (choice) {
            case 1:
                printf("Enter your voter ID to register: ");
                fgets(voterID, 20, stdin);
                voterID[strcspn(voterID, "\n")] = 0; // remove newline
                registerVoter(voterID);
                printf("Voter registered successfully!\n");
                break;

            case 2:
                printf("Enter your voter ID: ");
                fgets(voterID, 20, stdin);
                voterID[strcspn(voterID, "\n")] = 0; // remove newline
                printCandidates();
                printf("Select candidate by number: ");
                fgets(command, 100, stdin);
                int candidateIndex = atoi(command) - 1;
                vote(voterID, candidateIndex);
                break;

            case 3:
                printCandidates();
                break;

            case 4:
                displayResults();
                break;

            case 5:
                printf("Exiting the system.\n");
                exit(0);
                
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}