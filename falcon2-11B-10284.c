//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10

typedef struct {
    char name[20];
    int votes;
} Candidate;

int main() {
    // Initialize candidates
    Candidate candidates[MAX_CANDIDATES];
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }

    // Initialize voters
    int voters[MAX_VOTERS];
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i] = 0;
    }

    // Set up the election
    char *election = "Election for President";
    printf("%s\n", election);

    // Display the candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("Candidate %d: %s\n", i + 1, candidates[i].name);
    }

    // Get votes
    for (int i = 0; i < MAX_VOTERS; i++) {
        char name[20];
        printf("Enter your vote for Candidate #%d: ", i + 1);
        fgets(name, 20, stdin);

        // Check if the name is a valid candidate name
        for (int j = 0; j < MAX_CANDIDATES; j++) {
            if (strcmp(name, candidates[j].name) == 0) {
                voters[i] = j + 1;
                break;
            }
        }
    }

    // Count the votes
    int winner = -1;
    int max_votes = 0;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner = i;
        }
    }

    // Print the results
    printf("Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes == max_votes) {
            printf("Winner: Candidate %d (%d votes)\n", i + 1, max_votes);
            break;
        }
    }

    // Clean up
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        free(candidates[i].name);
    }

    return 0;
}