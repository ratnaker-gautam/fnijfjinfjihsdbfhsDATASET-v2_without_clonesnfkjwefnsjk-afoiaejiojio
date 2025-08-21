//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define CANDIDATES 5
#define VOTERS 10

struct candidate {
    char name[50];
    int votes;
};

void print_candidates(struct candidate candidates[]) {
    int i;
    for(i=0; i<CANDIDATES; i++) {
        printf("%d. %s\n", i+1, candidates[i].name);
    }
}

void sort_candidates(struct candidate candidates[]) {
    int i, j;
    for(i=0; i<CANDIDATES-1; i++) {
        for(j=i+1; j<CANDIDATES; j++) {
            if(candidates[i].votes < candidates[j].votes) {
                struct candidate temp = candidates[i];
                candidates[i] = candidates[j];
                candidates[j] = temp;
            }
        }
    }
}

void main() {
    struct candidate candidates[CANDIDATES];
    int i, j, choice, valid_choice = 0;
    char name[50];
    int votes[CANDIDATES] = {0};

    srand(time(NULL));

    // Initialize candidate names
    for(i=0; i<CANDIDATES; i++) {
        sprintf(candidates[i].name, "Candidate %d", i+1);
    }

    // Print initial candidate list
    printf("Initial candidate list:\n");
    print_candidates(candidates);

    // Simulate votes
    for(i=0; i<VOTERS; i++) {
        printf("\nVoter %d:\n", i+1);
        valid_choice = 0;
        while(!valid_choice) {
            printf("Enter candidate number: ");
            scanf("%d", &choice);
            if(choice >= 1 && choice <= CANDIDATES) {
                votes[choice-1]++;
                valid_choice = 1;
            } else {
                printf("Invalid choice. Please try again.\n");
            }
        }
    }

    // Print final candidate list with vote counts
    printf("\nFinal candidate list with vote counts:\n");
    for(i=0; i<CANDIDATES; i++) {
        printf("%d. %s - %d votes\n", i+1, candidates[i].name, votes[i]);
    }

    // Sort candidates by vote count
    sort_candidates(candidates);

    // Print sorted candidate list with vote counts
    printf("\nSorted candidate list with vote counts:\n");
    for(i=0; i<CANDIDATES; i++) {
        printf("%d. %s - %d votes\n", i+1, candidates[i].name, votes[i]);
    }
}