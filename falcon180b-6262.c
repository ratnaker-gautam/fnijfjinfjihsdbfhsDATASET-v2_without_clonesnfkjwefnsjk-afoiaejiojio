//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    char name[50];
    int voted;
    int vote;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

void addCandidate(char* name) {
    int i;
    for(i=0; i<MAX_CANDIDATES; i++) {
        if(candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            break;
        }
    }
}

void addVoter(char* name) {
    int i;
    for(i=0; i<MAX_VOTERS; i++) {
        if(voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            break;
        }
    }
}

void vote(char* voterName, int candidateIndex) {
    int i;
    for(i=0; i<MAX_VOTERS; i++) {
        if(strcmp(voters[i].name, voterName) == 0) {
            voters[i].voted = 1;
            voters[i].vote = candidateIndex;
            break;
        }
    }
}

void displayVotes() {
    int i, j, maxVotes = 0;
    for(i=0; i<MAX_CANDIDATES; i++) {
        if(candidates[i].name[0]!= '\0') {
            printf("%s: ", candidates[i].name);
            for(j=0; j<MAX_VOTERS; j++) {
                if(voters[j].voted && voters[j].vote == i) {
                    printf("%s ", voters[j].name);
                }
            }
            printf("\n");
        }
    }
}

int main() {
    int i, choice;

    addCandidate("Candidate 1");
    addCandidate("Candidate 2");
    addCandidate("Candidate 3");

    addVoter("Voter 1");
    addVoter("Voter 2");
    addVoter("Voter 3");

    do {
        printf("1. Vote\n2. Display Votes\n3. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter Voter Name: ");
                scanf("%s", voters[0].name);
                printf("Enter Candidate Name: ");
                scanf("%s", candidates[0].name);
                vote(voters[0].name, 0);
                break;
            case 2:
                displayVotes();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid Choice!\n");
        }
    } while(choice!= 3);

    return 0;
}