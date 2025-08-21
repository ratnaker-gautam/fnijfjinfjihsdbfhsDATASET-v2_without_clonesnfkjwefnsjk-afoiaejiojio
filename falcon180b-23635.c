//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES_PER_VOTER 10
#define MAX_VOTE_LENGTH 100

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes[MAX_VOTES_PER_VOTER];
} Candidate;

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int votes[MAX_CANDIDATES];
} Voter;

void initialize_candidates(Candidate *candidates) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes[0] = 0;
    }
}

void initialize_voters(Voter *voters) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].name[0] = '\0';
        voters[i].votes[0] = 0;
    }
}

void add_candidate(Candidate *candidates, char *name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            break;
        }
    }
}

void add_vote(Voter *voters, char *name, int vote) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            voters[i].votes[0] += vote;
            break;
        }
    }
}

int main() {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    initialize_candidates(candidates);
    initialize_voters(voters);

    int i, j, k;
    char name[MAX_VOTE_LENGTH];
    int vote;

    printf("Enter the names of the candidates:\n");
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] == '\0') {
            scanf("%s", name);
            add_candidate(candidates, name);
        }
    }

    printf("Enter the names of the voters:\n");
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].name[0] == '\0') {
            scanf("%s", name);
            add_vote(voters, name, 0);
        }
    }

    printf("Enter the votes:\n");
    for (i = 0; i < MAX_VOTERS; i++) {
        for (j = 0; j < MAX_VOTES_PER_VOTER; j++) {
            scanf("%d", &vote);
            add_vote(voters, voters[i].name, vote);
        }
    }

    printf("The results are:\n");
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0]!= '\0') {
            printf("%s: %d\n", candidates[i].name, candidates[i].votes[0]);
        }
    }

    return 0;
}