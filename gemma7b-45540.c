//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define MAX_VOTES 100

typedef struct Voter {
    char name[20];
    int vote;
    time_t timestamp;
} Voter;

struct Voter voters[MAX_VOTES];

void initializeVoters() {
    for (int i = 0; i < MAX_VOTES; i++) {
        voters[i].name[0] = '\0';
        voters[i].vote = -1;
        voters[i].timestamp = 0;
    }
}

void castVote(char* voterName, int candidate) {
    for (int i = 0; i < MAX_VOTES; i++) {
        if (strcmp(voters[i].name, voterName) == 0) {
            if (voters[i].vote == -1) {
                voters[i].vote = candidate;
                voters[i].timestamp = time(NULL);
                printf("Vote cast successfully!\n");
                return;
            } else {
                printf("You have already voted.\n");
            }
        }
    }

    printf("Error: voter not found.\n");
}

int main() {
    initializeVoters();

    char voterName[20];
    int candidate;

    printf("Enter your voter name: ");
    scanf("%s", voterName);

    printf("Enter the candidate number you want to vote for: ");
    scanf("%d", &candidate);

    castVote(voterName, candidate);

    return 0;
}