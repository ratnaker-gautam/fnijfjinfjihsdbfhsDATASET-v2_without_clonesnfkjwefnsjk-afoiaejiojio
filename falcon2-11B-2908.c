//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Candidate {
    char name[50];
    int votes;
};

int main() {
    int num_candidates = 3;
    struct Candidate candidates[num_candidates];

    // Initialize candidate names and votes
    strcpy(candidates[0].name, "Candidate A");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Candidate B");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Candidate C");
    candidates[2].votes = 0;

    int total_votes = 0;
    int vote = 0;

    while (vote!= 'q') {
        printf("\nElection Results\n");
        for (int i = 0; i < num_candidates; i++) {
            printf("%s - %d\n", candidates[i].name, candidates[i].votes);
        }

        printf("Enter your vote (q to quit): ");
        scanf("%s", &vote);

        if (vote!= 'q') {
            int index = 0;
            for (int i = 0; i < num_candidates; i++) {
                if (strcmp(vote, candidates[i].name) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == 0) {
                candidates[index].votes++;
            } else if (index == 1) {
                candidates[index].votes--;
            } else {
                candidates[index].votes--;
            }

            total_votes++;
        }
    }

    for (int i = 0; i < num_candidates; i++) {
        printf("%s - %d\n", candidates[i].name, candidates[i].votes);
    }

    printf("\nTotal votes: %d\n", total_votes);

    return 0;
}