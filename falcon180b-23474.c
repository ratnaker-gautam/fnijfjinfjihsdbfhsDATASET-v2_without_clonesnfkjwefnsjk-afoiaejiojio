//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int voterID;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

void addCandidate(char* name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            candidates[i].votes = 0;
            break;
        }
    }
}

void addVoter(char* name) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            voters[i].voterID = i + 1;
            break;
        }
    }
}

void vote(int voterID, int candidateID) {
    candidates[candidateID - 1].votes++;
    printf("Voter %d has voted for candidate %s.\n", voterID, candidates[candidateID - 1].name);
}

void displayResults() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0]!= '\0') {
            printf("%d. %s - %d votes\n", i + 1, candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        addCandidate("Candidate " + i);
    }
    for (i = 0; i < MAX_VOTERS; i++) {
        addVoter("Voter " + i);
    }
    int choice;
    while (1) {
        printf("1. Vote\n2. Display Results\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter voter ID: ");
                int voterID;
                scanf("%d", &voterID);
                printf("Enter candidate ID: ");
                int candidateID;
                scanf("%d", &candidateID);
                vote(voterID, candidateID);
                break;
            case 2:
                displayResults();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}