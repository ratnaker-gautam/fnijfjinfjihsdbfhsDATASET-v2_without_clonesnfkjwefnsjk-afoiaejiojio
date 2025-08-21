//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: creative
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
    char name[50];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalVoters = 0;
int totalCandidates = 0;

void addCandidate(const char* name) {
    if (totalCandidates < MAX_CANDIDATES) {
        strncpy(candidates[totalCandidates].name, name, 49);
        candidates[totalCandidates].votes = 0;
        totalCandidates++;
        printf("Candidate %s added successfully.\n", name);
    } else {
        printf("Maximum candidate limit reached!\n");
    }
}

void addVoter(const char* name) {
    if (totalVoters < MAX_VOTERS) {
        strncpy(voters[totalVoters].name, name, 49);
        voters[totalVoters].hasVoted = 0;
        totalVoters++;
        printf("Voter %s added successfully.\n", name);
    } else {
        printf("Maximum voter limit reached!\n");
    }
}

void castVote(const char* voterName, const char* candidateName) {
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].name, voterName) == 0) {
            if (voters[i].hasVoted == 1) {
                printf("Voter %s has already voted!\n", voterName);
                return;
            } else {
                for (int j = 0; j < totalCandidates; j++) {
                    if (strcmp(candidates[j].name, candidateName) == 0) {
                        candidates[j].votes++;
                        voters[i].hasVoted = 1;
                        printf("Vote casted for %s by voter %s.\n", candidateName, voterName);
                        return;
                    }
                }
                printf("Candidate %s not found!\n", candidateName);
                return;
            }
        }
    }
    printf("Voter %s not found!\n", voterName);
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("Candidate: %s, Votes: %d\n", candidates[i].name, candidates[i].votes);
    }
}

void menu();
void init();

int main() {
    init();
    menu();
    return 0;
}

void init() {
    printf("Welcome to the Electronic Voting System!\n");
    
    addCandidate("Alice");
    addCandidate("Bob");
    addCandidate("Charlie");
    addCandidate("Diana");
    addCandidate("Ethan");

    addVoter("John");
    addVoter("Lisa");
    addVoter("Mark");
    addVoter("Anna");
    addVoter("Tom");
}

void menu() {
    int choice;
    char voterName[50];
    char candidateName[50];
    
    do {
        printf("\nMenu:\n");
        printf("1. Cast Vote\n");
        printf("2. Display Results\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character from buffer
        
        switch (choice) {
            case 1:
                printf("Enter your name: ");
                fgets(voterName, sizeof(voterName), stdin);
                voterName[strcspn(voterName, "\n")] = 0; // Remove newline
                printf("Enter candidate name: ");
                fgets(candidateName, sizeof(candidateName), stdin);
                candidateName[strcspn(candidateName, "\n")] = 0; // Remove newline
                castVote(voterName, candidateName);
                break;
            case 2:
                displayResults();
                break;
            case 3:
                printf("Exiting the system. Thank you for participating!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 3);
}