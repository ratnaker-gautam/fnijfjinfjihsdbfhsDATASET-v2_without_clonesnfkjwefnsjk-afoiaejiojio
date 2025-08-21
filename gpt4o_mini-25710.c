//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int voterID;
    int hasVoted;
} Voter;

Voter voters[MAX_VOTERS];
Candidate candidates[MAX_CANDIDATES];
int totalVoters = 0;
int totalCandidates = 0;

// Function prototypes
void registerCandidate();
void registerVoter(int voterID);
void castVote(int voterID);
void displayResults();
int validateVoter(int voterID);
int validateCandidate(int candidateIndex);
void generateVoterID(int *voterID);
void initialize();

int main() {
    initialize();
    int choice, voterID;

    while (1) {
        printf("\n*** Electronic Voting System ***\n");
        printf("1. Register Candidate\n");
        printf("2. Register Voter\n");
        printf("3. Cast Vote\n");
        printf("4. Display Results\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerCandidate();
                break;
            case 2:
                printf("Enter Voter ID (1-%d): ", MAX_VOTERS);
                scanf("%d", &voterID);
                registerVoter(voterID);
                break;
            case 3:
                printf("Enter your Voter ID: ");
                scanf("%d", &voterID);
                castVote(voterID);
                break;
            case 4:
                displayResults();
                break;
            case 5:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

void initialize() {
    for (int i = 0; i < MAX_VOTERS; ++i) {
        voters[i].voterID = -1;
        voters[i].hasVoted = 0;
    }
    printf("Initialized voting system.\n");
}

void registerCandidate() {
    if (totalCandidates >= MAX_CANDIDATES) {
        printf("Candidate registration is full!\n");
        return;
    }

    printf("Enter candidate name: ");
    scanf("%s", candidates[totalCandidates].name);
    candidates[totalCandidates].votes = 0;
    totalCandidates++;
    printf("Candidate '%s' registered successfully!\n", candidates[totalCandidates - 1].name);
}

void registerVoter(int voterID) {
    if (totalVoters >= MAX_VOTERS) {
        printf("Voter registration is full!\n");
        return;
    }

    if (validateVoter(voterID)) {
        printf("Voter ID already registered!\n");
        return;
    }

    voters[totalVoters].voterID = voterID;
    voters[totalVoters].hasVoted = 0;
    totalVoters++;
    printf("Voter ID %d registered successfully!\n", voterID);
}

void castVote(int voterID) {
    int candidateIndex;

    if (!validateVoter(voterID)) {
        printf("Invalid Voter ID!\n");
        return;
    }

    for (int i = 0; i < totalVoters; i++) {
        if (voters[i].voterID == voterID && voters[i].hasVoted) {
            printf("Voter ID %d has already voted!\n", voterID);
            return;
        }
    }

    printf("Candidates:\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    printf("Select candidate number to vote: ");
    scanf("%d", &candidateIndex);
    candidateIndex--; // Adjusting for zero-based index

    if (!validateCandidate(candidateIndex)) {
        printf("Invalid candidate selection!\n");
        return;
    }

    candidates[candidateIndex].votes++;
    for (int i = 0; i < totalVoters; i++) {
        if (voters[i].voterID == voterID) {
            voters[i].hasVoted = 1;
            break;
        }
    }

    printf("Vote cast successfully for '%s'!\n", candidates[candidateIndex].name);
}

void displayResults() {
    printf("\n*** Voting Results ***\n");
    for (int i = 0; i < totalCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int validateVoter(int voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (voters[i].voterID == voterID) {
            return 1; // Voter exists
        }
    }
    return 0; // Voter not found
}

int validateCandidate(int candidateIndex) {
    return candidateIndex >= 0 && candidateIndex < totalCandidates;
}