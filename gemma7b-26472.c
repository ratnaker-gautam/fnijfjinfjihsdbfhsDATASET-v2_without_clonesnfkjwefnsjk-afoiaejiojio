//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5

typedef struct Candidate {
    char name[20];
    int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES];

void vote(char candidate) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] == candidate) {
            candidates[i].votes++;
            break;
        }
    }
}

int main() {
    // Initialize candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }

    // Get candidate names and votes
    printf("Enter candidate names, separated by commas: ");
    char input[200];
    scanf("%[^\n]%*c", input);

    // Parse candidate names and vote
    char *candidates_list = strtok(input, ",");
    while (candidates_list) {
        vote(candidates_list[0]);
        candidates_list = strtok(NULL, ",");
    }

    // Print results
    printf("Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] != '\0') {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }

    return 0;
}