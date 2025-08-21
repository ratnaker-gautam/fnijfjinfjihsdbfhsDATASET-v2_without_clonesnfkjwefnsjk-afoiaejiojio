//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Structure to represent a candidate
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Structure to represent a voter
typedef struct {
    int id;
    bool hasVoted;
} Voter;

// Function to initialize the candidates
void initializeCandidates(Candidate candidates[], int numCandidates) {
    for (int i = 0; i < numCandidates; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }
}

// Function to initialize the voters
void initializeVoters(Voter voters[], int numVoters) {
    for (int i = 0; i < numVoters; i++) {
        voters[i].id = i + 1;
        voters[i].hasVoted = false;
    }
}

// Function to add a candidate
void addCandidate(Candidate candidates[], int *numCandidates) {
    if (*numCandidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    printf("Enter the name of the candidate: ");
    scanf(" %s", candidates[*numCandidates].name);
    candidates[*numCandidates].votes = 0;
    (*numCandidates)++;
}

// Function to remove a candidate
void removeCandidate(Candidate candidates[], int *numCandidates) {
    if (*numCandidates <= 0) {
        printf("Error: No candidates to remove.\n");
        return;
    }
    printf("Enter the name of the candidate to remove: ");
    char name[50];
    scanf(" %s", name);
    for (int i = 0; i < *numCandidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            for (int j = i; j < *numCandidates - 1; j++) {
                candidates[j] = candidates[j + 1];
            }
            (*numCandidates)--;
            printf("Candidate removed successfully.\n");
            return;
        }
    }
    printf("Error: Candidate not found.\n");
}

// Function to cast a vote
void castVote(Candidate candidates[], int numCandidates, Voter voters[], int numVoters) {
    int voterId;
    printf("Enter your voter ID: ");
    scanf(" %d", &voterId);
    if (voterId < 1 || voterId > numVoters) {
        printf("Error: Invalid voter ID.\n");
        return;
    }
    if (voters[voterId - 1].hasVoted) {
        printf("Error: You have already voted.\n");
        return;
    }
    printf("List of candidates:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    int candidateId;
    printf("Enter the ID of the candidate you want to vote for: ");
    scanf(" %d", &candidateId);
    if (candidateId < 1 || candidateId > numCandidates) {
        printf("Error: Invalid candidate ID.\n");
        return;
    }
    candidates[candidateId - 1].votes++;
    voters[voterId - 1].hasVoted = true;
    printf("Vote cast successfully.\n");
}

// Function to display the results
void displayResults(Candidate candidates[], int numCandidates) {
    printf("Election Results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
    int maxVotes = 0;
    int winnerId;
    for (int i = 0; i < numCandidates; i++) {
        if (candidates[i].votes > maxVotes) {
            maxVotes = candidates[i].votes;
            winnerId = i;
        }
    }
    printf("The winner is: %s\n", candidates[winnerId].name);
}

// Main function
int main() {
    // Initialize candidates and voters
    Candidate candidates[MAX_CANDIDATES];
    initializeCandidates(candidates, 0);
    Voter voters[MAX_VOTERS];
    initializeVoters(voters, MAX_VOTERS);

    // Get the number of candidates and voters
    int numCandidates;
    printf("Enter the number of candidates: ");
    scanf(" %d", &numCandidates);
    if (numCandidates > MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates is %d.\n", MAX_CANDIDATES);
        return 1;
    }
    int numVoters;
    printf("Enter the number of voters: ");
    scanf(" %d", &numVoters);
    if (numVoters > MAX_VOTERS) {
        printf("Error: Maximum number of voters is %d.\n", MAX_VOTERS);
        return 1;
    }

    // Enter candidate names
    for (int i = 0; i < numCandidates; i++) {
        printf("Enter the name of candidate %d: ", i + 1);
        scanf(" %s", candidates[i].name);
    }

    // Main loop
    while (true) {
        // Display the menu
        printf("\nElectronic Voting System\n");
        printf("1. Add a candidate\n");
        printf("2. Remove a candidate\n");
        printf("3. Cast a vote\n");
        printf("4. Display results\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        // Get the user's choice
        int choice;
        scanf(" %d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                addCandidate(candidates, &numCandidates);
                break;
            case 2:
                removeCandidate(candidates, &numCandidates);
                break;
            case 3:
                castVote(candidates, numCandidates, voters, numVoters);
                break;
            case 4:
                displayResults(candidates, numCandidates);
                break;
            case 5:
                printf("Exiting the system.\n");
                return 0;
            default:
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    }
    
    return 0;
}