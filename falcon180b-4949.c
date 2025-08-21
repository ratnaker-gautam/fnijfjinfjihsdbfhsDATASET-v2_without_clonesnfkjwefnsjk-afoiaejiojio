//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES 10

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int vote;
} Voter;

int main() {
    int numCandidates, numVoters, numVotes;
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];

    // Initialize all candidates with zero votes
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }

    // Initialize all voters with no vote
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].vote = -1;
    }

    // Get number of candidates, voters, and votes
    printf("Enter the number of candidates: ");
    scanf("%d", &numCandidates);

    printf("Enter the number of voters: ");
    scanf("%d", &numVoters);

    printf("Enter the number of votes per voter: ");
    scanf("%d", &numVotes);

    // Get candidate names and store them in the candidates array
    for (int i = 0; i < numCandidates; i++) {
        printf("Enter candidate %d name: ", i+1);
        scanf("%s", candidates[i].name);
    }

    // Get voter names and store them in the voters array
    for (int i = 0; i < numVoters; i++) {
        printf("Enter voter %d name: ", i+1);
        scanf("%s", voters[i].name);
    }

    // Get votes from voters and update candidate vote counts
    for (int i = 0; i < numVoters; i++) {
        for (int j = 0; j < numVotes; j++) {
            printf("Voter %s vote %d: ", voters[i].name, j+1);
            scanf("%d", &voters[i].vote);
            if (voters[i].vote >= 0 && voters[i].vote <= numCandidates) {
                candidates[voters[i].vote - 1].votes++;
            }
        }
    }

    // Print the results
    printf("\nResults:\n");
    for (int i = 0; i < numCandidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}