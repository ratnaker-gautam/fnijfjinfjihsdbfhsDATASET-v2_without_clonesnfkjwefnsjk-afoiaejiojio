//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_CANDIDATES 5

typedef struct {
    char *name;
    int votes;
} candidate_t;

candidate_t candidates[NUM_CANDIDATES] = {
    {"Alice", 0},
    {"Bob", 0},
    {"Charlie", 0},
    {"Dave", 0},
    {"Eve", 0}
};

int main() {
    // Initialize the voting system
    printf("Welcome to the Surrealist Electronic Voting System!\n");
    printf("Please cast your vote by entering the name of your preferred candidate.\n");

    // Get the voter's input
    char input[100];
    printf("> ");
    fgets(input, sizeof(input), stdin);

    // Find the candidate with the matching name
    int i;
    for (i = 0; i < NUM_CANDIDATES; i++) {
        if (strcmp(input, candidates[i].name) == 0) {
            break;
        }
    }

    // If the candidate was found, increment their vote count
    if (i < NUM_CANDIDATES) {
        candidates[i].votes++;
        printf("Vote cast for %s.\n", candidates[i].name);
    } else {
        printf("Invalid candidate name. Please try again.\n");
    }

    // Print the current vote counts
    printf("Current vote counts:\n");
    for (i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}