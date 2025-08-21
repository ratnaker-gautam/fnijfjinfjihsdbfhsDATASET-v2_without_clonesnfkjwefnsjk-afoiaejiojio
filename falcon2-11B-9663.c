//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define structures for candidate and voter information
typedef struct CandidateInfo {
    char name[100];
    int votes;
} Candidate;

typedef struct VoterInfo {
    char name[100];
    int age;
} Voter;

// Function prototypes
void printCandidates(Candidate candidates[]);
void printVoters(Voter voters[]);
int checkVoterEligibility(Voter voter);

// Main function
int main() {
    // Initialize candidate and voter arrays
    Candidate candidates[10] = {
        {"John Doe", 0},
        {"Jane Smith", 0},
        {"Bob Johnson", 0},
        {"Alice Brown", 0},
        {"Charlie Davis", 0},
        {"David Wilson", 0},
        {"Emily White", 0},
        {"Frank Black", 0},
        {"Grace Green", 0},
        {"Henry Gray", 0}
    };

    Voter voters[100] = {
        {"Alice Brown", 25},
        {"Bob Johnson", 25},
        {"Charlie Davis", 25},
        {"David Wilson", 25},
        {"Emily White", 25},
        {"Frank Black", 25},
        {"Grace Green", 25},
        {"Henry Gray", 25},
        {"Jane Smith", 25},
        {"John Doe", 25}
    };

    // Print candidate and voter information
    printf("Candidates:\n");
    printCandidates(candidates);

    printf("Voters:\n");
    printVoters(voters);

    // Set up the voting system
    int numVotes = 0;
    int totalVotes = 0;

    // Loop through each voter
    for (int i = 0; i < 10; i++) {
        Voter voter = voters[i];

        // Check voter eligibility
        if (checkVoterEligibility(voter) == 1) {
            printf("Welcome %s, please vote!\n", voter.name);

            // Increment candidate votes
            for (int j = 0; j < 10; j++) {
                Candidate candidate = candidates[j];

                if (strcmp(voter.name, candidate.name) == 0) {
                    candidate.votes++;
                    numVotes++;
                    totalVotes++;
                }
            }

            // Print candidate votes
            printf("Candidates:\n");
            printCandidates(candidates);

            // Print total votes and percentage of votes
            printf("Total votes: %d\n", numVotes);
            printf("Percentage of votes: %.2f%%\n", (float)numVotes / (float)totalVotes * 100);

            // Reset candidate votes
            for (int j = 0; j < 10; j++) {
                Candidate candidate = candidates[j];
                candidate.votes = 0;
            }

            // Reset voter eligibility
            voter.age = -1;
        }
    }

    // Print final results
    printf("Final Results:\n");
    printCandidates(candidates);

    return 0;
}

// Function to print candidate information
void printCandidates(Candidate candidates[]) {
    int numCandidates = sizeof(candidates) / sizeof(Candidate);

    printf("Candidate\t\tVotes\n");
    printf("----------------\t---------------------\n");

    for (int i = 0; i < numCandidates; i++) {
        Candidate candidate = candidates[i];

        printf("%s\t\t\t%d\n", candidate.name, candidate.votes);
    }
}

// Function to print voter information
void printVoters(Voter voters[]) {
    int numVoters = sizeof(voters) / sizeof(Voter);

    printf("Voter\t\tAge\n");
    printf("----------------\t---------------------\n");

    for (int i = 0; i < numVoters; i++) {
        Voter voter = voters[i];

        printf("%s\t\t%d\n", voter.name, voter.age);
    }
}

// Function to check voter eligibility
int checkVoterEligibility(Voter voter) {
    if (voter.age >= 18) {
        return 1;
    } else {
        return 0;
    }
}