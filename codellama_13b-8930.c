//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10
#define MAX_VOTES 1000

typedef struct {
    char name[256];
    int vote_count;
} candidate_t;

typedef struct {
    char name[256];
    char password[256];
    int vote_count;
} voter_t;

int main() {
    srand(time(NULL));

    candidate_t candidates[MAX_CANDIDATES];
    voter_t voters[MAX_VOTERS];
    int votes[MAX_VOTES];

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "Candidate ");
        candidates[i].vote_count = 0;
    }

    for (int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].name, "Voter ");
        voters[i].vote_count = 0;
        sprintf(voters[i].password, "Password %d", i);
    }

    for (int i = 0; i < MAX_VOTES; i++) {
        votes[i] = rand() % MAX_CANDIDATES;
        candidates[votes[i]].vote_count++;
    }

    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].vote_count > 0) {
            printf("Voter %s has voted for candidate %s\n", voters[i].name, candidates[votes[i]].name);
        }
    }

    return 0;
}