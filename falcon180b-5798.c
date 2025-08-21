//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    char name[50];
    int voterID;
    int voted;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

void addCandidate(char* name) {
    int i;
    for(i=0; i<MAX_CANDIDATES; i++) {
        if(candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            candidates[i].votes = 0;
            return;
        }
    }
}

void addVoter(char* name, int voterID) {
    int i;
    for(i=0; i<MAX_VOTERS; i++) {
        if(voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            voters[i].voterID = voterID;
            voters[i].voted = 0;
            return;
        }
    }
}

void vote(int voterID, int candidateID) {
    int i;
    for(i=0; i<MAX_VOTERS; i++) {
        if(voters[i].voterID == voterID &&!voters[i].voted) {
            candidates[candidateID-1].votes++;
            voters[i].voted = 1;
            return;
        }
    }
}

void printResults() {
    int i, j;
    for(i=0; i<MAX_CANDIDATES; i++) {
        if(candidates[i].name[0]!= '\0') {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    int choice, voterID, candidateID;

    addCandidate("John Doe");
    addCandidate("Jane Smith");

    addVoter("Alice", 1);
    addVoter("Bob", 2);

    while(1) {
        printf("1. Vote\n2. View results\n3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter your voter ID: ");
                scanf("%d", &voterID);
                printf("Enter the candidate ID: ");
                scanf("%d", &candidateID);
                vote(voterID, candidateID);
                break;
            case 2:
                printResults();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}