//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define PASSWORD "securepassword"  // Simple password for admin access

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int hasVoted; // 1 if voted, 0 if not voted
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int totalCandidates = 0;
int totalVoters = 0;

void initializeCandidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    totalCandidates = 3; // Three candidates
}

void initializeVoters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        snprintf(voters[i].name, sizeof(voters[i].name), "Voter%d", i + 1);
        voters[i].hasVoted = 0; // Initially, no voter has voted
    }
    totalVoters = MAX_VOTERS; // Total voters set to MAX_VOTERS
}

void displayCandidates() {
    printf("Candidates:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int vote(char *voterName, int candidateIndex) {
    if (candidateIndex < 0 || candidateIndex >= totalCandidates) {
        printf("Invalid candidate index.\n");
        return -1;
    }
    
    for (int i = 0; i < totalVoters; i++) {
        if (strcmp(voters[i].name, voterName) == 0) {
            if (voters[i].hasVoted) {
                printf("You have already voted!\n");
                return -1;
            } else {
                voters[i].hasVoted = 1; // Mark voter as having voted
                candidates[candidateIndex].votes++; // Increment votes for selected candidate
                printf("%s has successfully voted for %s!\n", voterName, candidates[candidateIndex].name);
                return 0;
            }
        }
    }
    
    printf("Voter not found.\n");
    return -1;
}

void displayResults() {
    printf("\nElection Results:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void adminInterface() {
    char inputPassword[50];
    printf("Enter admin password: ");
    scanf("%s", inputPassword);
    
    if (strcmp(inputPassword, PASSWORD) != 0) {
        printf("Incorrect password! Access denied.\n");
        return;
    }
    
    printf("Admin Interface\n");
    displayResults();
}

int main() {
    int choice;
    char voterName[50];
    
    srand(time(NULL));
    
    initializeCandidates();
    initializeVoters();
    
    while (1) {
        printf("\nElectronic Voting System\n");
        printf("1. Display Candidates\n");
        printf("2. Vote\n");
        printf("3. Admin Access\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayCandidates();
                break;
            case 2:
                printf("Enter your name (e.g., Voter1): ");
                scanf("%s", voterName);
                displayCandidates();
                printf("Choose a candidate (1-%d): ", totalCandidates);
                int candidateChoice;
                scanf("%d", &candidateChoice);
                vote(voterName, candidateChoice - 1);
                break;
            case 3:
                adminInterface();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}