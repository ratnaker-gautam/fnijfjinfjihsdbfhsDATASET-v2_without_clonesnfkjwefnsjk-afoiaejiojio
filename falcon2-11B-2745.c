//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10
#define MAX_VOTES 100000

typedef struct {
    char name[50];
    int votes;
} Candidate;

int main() {
    // Create array of candidates
    Candidate candidates[MAX_CANDIDATES];
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].votes = 0;
    }

    // Read candidates' names and votes
    printf("Enter the name of candidate 1: ");
    scanf("%s", candidates[0].name);
    printf("Enter the name of candidate 2: ");
    scanf("%s", candidates[1].name);
    //... Repeat for all candidates

    int total_votes = 0;

    // Read votes
    printf("Enter the number of voters: ");
    scanf("%d", &total_votes);
    for (int i = 0; i < total_votes; i++) {
        int vote;
        printf("Enter the vote for voter %d: ", i + 1);
        scanf("%d", &vote);

        // Increment the vote count for the chosen candidate
        for (int j = 0; j < MAX_CANDIDATES; j++) {
            if (strcmp(candidates[j].name, "candidate 1") == 0) {
                candidates[j].votes++;
                break;
            }
            if (strcmp(candidates[j].name, "candidate 2") == 0) {
                candidates[j].votes++;
                break;
            }
        }
    }

    // Print the results
    printf("Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    return 0;
}