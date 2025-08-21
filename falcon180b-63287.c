//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[50];
    int votes;
} candidate;

void main() {
    int num_candidates, i;
    candidate *candidates;
    char choice;

    printf("Welcome to the Romantic Electronic Voting System!\n");
    printf("Enter the number of candidates: ");
    scanf("%d", &num_candidates);

    candidates = (candidate*)malloc(num_candidates * sizeof(candidate));

    for (i = 0; i < num_candidates; i++) {
        printf("Enter the name of candidate %d: ", i+1);
        scanf("%s", candidates[i].name);
        candidates[i].votes = 0;
    }

    printf("\nThe candidates are:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", i+1, candidates[i].name);
    }

    printf("\nPlease enter your choice: ");
    scanf("%c", &choice);

    switch (choice) {
        case '1':
            candidates[0].votes++;
            printf("\nYou have voted for %s.\n", candidates[0].name);
            break;
        case '2':
            candidates[1].votes++;
            printf("\nYou have voted for %s.\n", candidates[1].name);
            break;
        // Add cases for more candidates

        default:
            printf("\nInvalid choice.\n");
    }

    printf("\nThe results are:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    free(candidates);

    return 0;
}