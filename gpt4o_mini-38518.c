//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VOTERS 1000
#define MAX_CANDIDATES 5
#define VOTER_ID_LENGTH 12
#define CANDIDATE_NAME_LENGTH 50

typedef struct {
    char name[CANDIDATE_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char voterID[VOTER_ID_LENGTH];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

void initializeCandidates() {
    strcpy(candidates[0].name, "NeuralNet Nomad");
    strcpy(candidates[1].name, "CyberNinja");
    strcpy(candidates[2].name, "Quantum Oracle");
    strcpy(candidates[3].name, "Data Thief");
    strcpy(candidates[4].name, "Synthwave Guardian");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void initializeVoters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].voterID, "");
        voters[i].hasVoted = 0;
    }
}

int isVoterEligible(char *voterID) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0) {
            return voters[i].hasVoted == 0; // Eligible if has not voted
        }
    }
    return 0; // Not eligible if not found
}

void registerVoter(char *voterID) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].voterID, "") == 0) {
            strcpy(voters[i].voterID, voterID);
            voters[i].hasVoted = 0;
            printf("Voter registered: %s\n", voterID);
            return;
        }
    }
}

void displayCandidates() {
    printf("=== Candidates ===\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

void castVote(char *voterID, int candidateIndex) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].voterID, voterID) == 0 && voters[i].hasVoted == 0) {
            candidates[candidateIndex].votes++;
            voters[i].hasVoted = 1;
            printf("%s successfully voted for %s\n", voterID, candidates[candidateIndex].name);
            return;
        }
    }
    printf("Voting process failed for %s.\n", voterID);
}

void displayResults() {
    printf("=== Election Results ===\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void generateRandomVoterID(char *voterID) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (size_t i = 0; i < VOTER_ID_LENGTH - 1; i++) {
        voterID[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    voterID[VOTER_ID_LENGTH - 1] = '\0';
}

int main() {
    srand(time(NULL)); // Seed for random voter ID generation
    initializeCandidates();
    initializeVoters();

    int choice, candidateIndex;
    char voterID[VOTER_ID_LENGTH];

    while (1) {
        printf("\n=== Cyberpunk Election System ===\n");
        printf("1. Register Voter\n");
        printf("2. Cast Vote\n");
        printf("3. Display Candidates\n");
        printf("4. Display Results\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                generateRandomVoterID(voterID);
                registerVoter(voterID);
                break;
            case 2:
                printf("Enter Voter ID: ");
                scanf("%s", voterID);
                if (!isVoterEligible(voterID)) {
                    printf("You are not eligible to vote or have already voted!\n");
                    break;
                }
                displayCandidates();
                printf("Select a candidate by number: ");
                scanf("%d", &candidateIndex);
                castVote(voterID, candidateIndex - 1);
                break;
            case 3:
                displayCandidates();
                break;
            case 4:
                displayResults();
                break;
            case 5:
                printf("Exiting the system... Stay safe in the shadows.\n");
                exit(0);
            default:
                printf("Invalid choice! Embrace the chaos!\n");
        }
    }

    return 0;
}