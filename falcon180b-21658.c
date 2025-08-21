//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate;

candidate candidates[MAX_CANDIDATES];

void add_candidate(candidate* c) {
    int i;
    for(i=0; i<MAX_CANDIDATES; i++) {
        if(strcmp(c->name, candidates[i].name) == 0) {
            candidates[i].votes++;
            return;
        }
    }
    strcpy(candidates[MAX_CANDIDATES-1].name, c->name);
    candidates[MAX_CANDIDATES-1].votes = 1;
}

int main() {
    int i, j, choice, num_candidates = 0;
    char input[100];

    for(i=0; i<MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }

    printf("Welcome to the Electronic Voting System!\n");
    printf("Please enter the number of candidates (maximum %d): ", MAX_CANDIDATES);
    scanf("%d", &num_candidates);

    for(i=0; i<num_candidates; i++) {
        printf("Enter the name of candidate %d: ", i+1);
        scanf("%s", input);
        strcpy(candidates[i].name, input);
    }

    printf("\nPlease choose a candidate to vote for:\n");
    for(i=0; i<num_candidates; i++) {
        printf("%d. %s\n", i+1, candidates[i].name);
    }

    scanf("%d", &choice);

    add_candidate(&candidates[choice-1]);

    printf("\nVoting completed successfully!\n");
    for(i=0; i<num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}