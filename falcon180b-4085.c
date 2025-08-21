//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTER_NAME_LENGTH 50
#define MAX_CANDIDATE_NAME_LENGTH 50

typedef struct {
    char name[MAX_CANDIDATE_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char name[MAX_VOTER_NAME_LENGTH];
    int voterID;
} Voter;

int main() {
    // Initialize candidates and voters
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int numCandidates = 0;
    int numVoters = 0;

    // Read in candidate information
    FILE *candidatesFile = fopen("candidates.txt", "r");
    if (candidatesFile == NULL) {
        printf("Error: could not open candidates file.\n");
        return 1;
    }
    char line[MAX_CANDIDATE_NAME_LENGTH + 1];
    while (fgets(line, MAX_CANDIDATE_NAME_LENGTH, candidatesFile)!= NULL) {
        strcpy(candidates[numCandidates].name, line);
        candidates[numCandidates].votes = 0;
        numCandidates++;
    }
    fclose(candidatesFile);

    // Read in voter information
    FILE *votersFile = fopen("voters.txt", "r");
    if (votersFile == NULL) {
        printf("Error: could not open voters file.\n");
        return 1;
    }
    while (fgets(line, MAX_VOTER_NAME_LENGTH, votersFile)!= NULL) {
        strcpy(voters[numVoters].name, line);
        voters[numVoters].voterID = numVoters + 1;
        numVoters++;
    }
    fclose(votersFile);

    // Print out ballot
    printf("Electronic Voting System\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    printf("Select a candidate to vote for:\n");

    // Get voter's choice
    int choice;
    scanf("%d", &choice);
    if (choice < 1 || choice > numCandidates) {
        printf("Invalid choice.\n");
        return 1;
    }

    // Increment candidate's vote count
    candidates[choice - 1].votes++;

    // Print out results
    printf("Election results:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%d. %s - %d votes\n", i + 1, candidates[i].name, candidates[i].votes);
    }

    return 0;
}