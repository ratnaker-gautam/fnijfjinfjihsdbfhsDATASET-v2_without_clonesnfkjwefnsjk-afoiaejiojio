//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes[MAX_CANDIDATES];
} Voter;

typedef struct {
    char name[50];
    int votes;
} Candidate;

void generateRandomVoter(Voter* voter) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        voter->votes[i] = rand() % 3;
    }
}

int main() {
    srand(time(0));

    // Generate candidates
    Candidate candidates[MAX_CANDIDATES];
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = 0;
        candidates[i].votes = 0;
    }

    // Generate voters
    Voter voters[MAX_VOTERS];
    for (int i = 0; i < MAX_VOTERS; i++) {
        generateRandomVoter(&voters[i]);
    }

    // Start voting
    printf("Voting started!\n");
    for (int i = 0; i < MAX_VOTERS; i++) {
        printf("Voter %d: %s\n", i + 1, voters[i].name);
        for (int j = 0; j < MAX_CANDIDATES; j++) {
            if (voters[i].votes[j] > 0) {
                candidates[j].votes++;
                candidates[j].name[0] = 0;
            }
        }
    }

    // Print results
    printf("\nVoting ended!\n");
    printf("Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > 0) {
            printf("Candidate %d: %s - %d votes\n", i + 1, candidates[i].name, candidates[i].votes);
        }
    }

    return 0;
}