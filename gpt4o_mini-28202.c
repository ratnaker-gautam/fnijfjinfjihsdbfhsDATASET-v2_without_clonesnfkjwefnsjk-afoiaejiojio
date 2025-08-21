//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: unmistakable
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
    char voter_id[10];
    int has_voted;  // 0 for false, 1 for true
} Voter;

// Function declarations
void displayCandidates(Candidate candidates[], int size);
void castVote(Candidate candidates[], int numCandidates, Voter voters[], int numVoters);
void tallyVotes(Candidate candidates[], int numCandidates);
void initializeCandidates(Candidate candidates[]);
void initializeVoters(Voter voters[], int numVoters);

int main() {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int numCandidates = 0, numVoters = MAX_VOTERS;
    char choice;

    initializeCandidates(candidates);
    numCandidates = MAX_CANDIDATES;
    initializeVoters(voters, numVoters);

    do {
        printf("\nElectronic Voting System\n");
        printf("1. Display Candidates\n");
        printf("2. Cast Vote\n");
        printf("3. Tally Votes\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        choice = getchar();
        while (getchar() != '\n'); // clear the input buffer

        switch(choice) {
            case '1':
                displayCandidates(candidates, numCandidates);
                break;
            case '2':
                castVote(candidates, numCandidates, voters, numVoters);
                break;
            case '3':
                tallyVotes(candidates, numCandidates);
                break;
            case '4':
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Please select again.\n");
        }
    } while (choice != '4');

    return 0;
}

void initializeCandidates(Candidate candidates[]) {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Eleanor");
    
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void initializeVoters(Voter voters[], int size) {
    for (int i = 0; i < size; i++) {
        snprintf(voters[i].voter_id, sizeof(voters[i].voter_id), "VOTER%d", i + 1);
        voters[i].has_voted = 0;  // Initially, no voter has voted
    }
}

void displayCandidates(Candidate candidates[], int size) {
    printf("\nCandidates List:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

void castVote(Candidate candidates[], int numCandidates, Voter voters[], int numVoters) {
    char voterId[10];
    int vote;

    printf("Enter your voter ID: ");
    scanf("%s", voterId);
    getchar();  // clear buffer after scanf

    // Check if voter has already voted
    for (int i = 0; i < numVoters; i++) {
        if (strcmp(voters[i].voter_id, voterId) == 0) {
            if (voters[i].has_voted) {
                printf("You have already voted!\n");
                return;
            }
        }
    }

    displayCandidates(candidates, numCandidates);
    printf("Select the candidate number you want to vote for: ");
    scanf("%d", &vote);
    getchar();  // clear buffer after scanf

    if (vote < 1 || vote > numCandidates) {
        printf("Invalid choice. Vote not cast.\n");
        return;
    }

    candidates[vote - 1].votes++;  // Increment votes for the chosen candidate
    
    // Mark the voter as having voted
    for (int i = 0; i < numVoters; i++) {
        if (strcmp(voters[i].voter_id, voterId) == 0) {
            voters[i].has_voted = 1;
            break;
        }
    }

    printf("Vote cast successfully!\n");
}

void tallyVotes(Candidate candidates[], int numCandidates) {
    printf("\nVoting Results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Determine the winner
    int maxVotes = -1;
    char winner[50];
    for (int i = 0; i < numCandidates; i++) {
        if (candidates[i].votes > maxVotes) {
            maxVotes = candidates[i].votes;
            strcpy(winner, candidates[i].name);
        }
    }

    printf("Winner: %s with %d votes!\n", winner, maxVotes);
}