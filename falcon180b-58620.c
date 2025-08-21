//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES_PER_VOTER 3
#define MAX_VOTE_LENGTH 50

typedef struct {
    char name[MAX_VOTE_LENGTH];
    char vote[MAX_VOTE_LENGTH];
} Vote;

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes;
} Candidate;

typedef struct {
    Candidate candidates[MAX_CANDIDATES];
    Vote votes[MAX_VOTERS][MAX_VOTES_PER_VOTER];
} Election;

int main() {
    Election election;
    memset(&election, 0, sizeof(election));

    // Add candidates
    strcpy(election.candidates[0].name, "Alice");
    strcpy(election.candidates[1].name, "Bob");
    strcpy(election.candidates[2].name, "Charlie");

    // Add votes
    strcpy(election.votes[0][0].name, "John");
    strcpy(election.votes[0][0].vote, "Alice");
    strcpy(election.votes[1][0].name, "Jane");
    strcpy(election.votes[1][0].vote, "Alice");
    strcpy(election.votes[2][0].name, "Jim");
    strcpy(election.votes[2][0].vote, "Bob");
    strcpy(election.votes[3][0].name, "Sarah");
    strcpy(election.votes[3][0].vote, "Bob");

    // Count votes
    for (int i = 0; i < MAX_VOTERS; i++) {
        for (int j = 0; j < MAX_VOTES_PER_VOTER; j++) {
            if (strcmp(election.votes[i][j].vote, "Alice") == 0) {
                election.candidates[0].votes++;
            } else if (strcmp(election.votes[i][j].vote, "Bob") == 0) {
                election.candidates[1].votes++;
            } else if (strcmp(election.votes[i][j].vote, "Charlie") == 0) {
                election.candidates[2].votes++;
            }
        }
    }

    // Print results
    printf("Election results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", election.candidates[i].name, election.candidates[i].votes);
    }

    return 0;
}