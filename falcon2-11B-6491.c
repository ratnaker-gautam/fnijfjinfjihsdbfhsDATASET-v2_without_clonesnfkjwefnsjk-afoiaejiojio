//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10

typedef struct {
    char name[100];
    int votes;
} Candidate;

typedef struct {
    int voter_id;
    Candidate candidates[MAX_CANDIDATES];
} Voter;

int main() {
    Voter voters[MAX_VOTERS];
    int num_voters = 0;

    // Initialize voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].voter_id = i + 1;
        strcpy(voters[i].candidates[0].name, "Candidate 1");
        voters[i].candidates[0].votes = 0;
        strcpy(voters[i].candidates[1].name, "Candidate 2");
        voters[i].candidates[1].votes = 0;
        strcpy(voters[i].candidates[2].name, "Candidate 3");
        voters[i].candidates[2].votes = 0;
        strcpy(voters[i].candidates[3].name, "Candidate 4");
        voters[i].candidates[3].votes = 0;
        strcpy(voters[i].candidates[4].name, "Candidate 5");
        voters[i].candidates[4].votes = 0;
        strcpy(voters[i].candidates[5].name, "Candidate 6");
        voters[i].candidates[5].votes = 0;
        strcpy(voters[i].candidates[6].name, "Candidate 7");
        voters[i].candidates[6].votes = 0;
        strcpy(voters[i].candidates[7].name, "Candidate 8");
        voters[i].candidates[7].votes = 0;
        strcpy(voters[i].candidates[8].name, "Candidate 9");
        voters[i].candidates[8].votes = 0;
        strcpy(voters[i].candidates[9].name, "Candidate 10");
        voters[i].candidates[9].votes = 0;
    }

    // Print voters
    printf("Voters:\n");
    for (int i = 0; i < MAX_VOTERS; i++) {
        printf("Voter %d: ", i + 1);
        for (int j = 0; j < MAX_CANDIDATES; j++) {
            printf("%s (%d)\n", voters[i].candidates[j].name, voters[i].candidates[j].votes);
        }
    }

    // Print results
    printf("\nResults:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s - %d\n", voters[0].candidates[i].name, voters[0].candidates[i].votes);
    }

    return 0;
}