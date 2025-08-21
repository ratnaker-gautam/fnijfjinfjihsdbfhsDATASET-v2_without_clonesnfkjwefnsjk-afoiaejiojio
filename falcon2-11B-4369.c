//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int votes;
} Voter;

typedef struct {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
} VotingSystem;

int main(void) {
    VotingSystem votingSystem;

    char name[50];
    int choice;

    printf("Welcome to the Paranoid Electronic Voting System!\n");

    for (int i = 0; i < MAX_VOTERS; i++) {
        votingSystem.voters[i].name[0] = 0;
        votingSystem.voters[i].votes = 0;
    }

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        votingSystem.candidates[i].name[0] = 0;
        votingSystem.candidates[i].votes = 0;
    }

    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);

    while (strcmp(name, "exit")!= 0) {
        printf("Please enter your vote: ");
        fgets(name, sizeof(name), stdin);

        if (strcmp(name, "exit") == 0) {
            printf("Goodbye!\n");
            return 0;
        }

        for (int i = 0; i < MAX_CANDIDATES; i++) {
            if (strcmp(name, votingSystem.candidates[i].name) == 0) {
                votingSystem.candidates[i].votes++;
                break;
            }
        }

        printf("Your vote has been recorded.\n");
    }

    printf("Election Results:\n");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", votingSystem.candidates[i].name, votingSystem.candidates[i].votes);
    }

    printf("Thank you for voting!\n");

    return 0;
}