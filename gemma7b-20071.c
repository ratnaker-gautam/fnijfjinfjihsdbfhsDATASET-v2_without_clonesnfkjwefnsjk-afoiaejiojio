//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CANDIDATES 5
#define MAX_VOTES 100

typedef struct Voter {
    char name[255];
    int vote;
} Voter;

void vote(Voter *v, int candidate) {
    if (v->vote == -1) {
        v->vote = candidate;
    }
}

int main() {
    Voter voters[MAX_VOTES];
    int i, j, candidate, vote_count[MAX_CANDIDATES] = {0};
    char username[255];

    for (i = 0; i < MAX_VOTES; i++) {
        voters[i].vote = -1;
    }

    printf("Enter your username: ");
    scanf("%s", username);

    for (i = 0; voters[i].name[0] != '\0'; i++) {
        if (strcmp(username, voters[i].name) == 0) {
            printf("You have already voted.\n");
            return 0;
        }
    }

    printf("Enter the candidate number you want to vote for: ");
    scanf("%d", &candidate);

    vote(&voters[i], candidate);

    vote_count[candidate]++;

    printf("Thank you for voting, %s!\n", username);

    for (j = 0; j < MAX_CANDIDATES; j++) {
        printf("Candidate %d: %d votes\n", j + 1, vote_count[j]);
    }

    return 0;
}