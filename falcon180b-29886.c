//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES 10

typedef struct {
    char name[50];
    int votes[MAX_CANDIDATES];
} Candidate;

typedef struct {
    char name[50];
    int vote;
} Voter;

void read_candidates(Candidate candidates[], int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        printf("Enter candidate name: ");
        scanf("%s", candidates[i].name);
    }
}

void read_voters(Voter voters[], int num_voters) {
    for (int i = 0; i < num_voters; i++) {
        printf("Enter voter name: ");
        scanf("%s", voters[i].name);
        printf("Enter number of votes for %s: ", voters[i].name);
        for (int j = 0; j < MAX_CANDIDATES; j++) {
            scanf("%d", &voters[i].vote);
        }
    }
}

int main() {
    int num_candidates, num_voters;
    printf("Enter number of candidates: ");
    scanf("%d", &num_candidates);
    printf("Enter number of voters: ");
    scanf("%d", &num_voters);

    Candidate candidates[num_candidates];
    Voter voters[num_voters];

    read_candidates(candidates, num_candidates);
    read_voters(voters, num_voters);

    int total_votes[num_candidates];
    memset(total_votes, 0, sizeof(total_votes));

    for (int i = 0; i < num_voters; i++) {
        for (int j = 0; j < MAX_CANDIDATES; j++) {
            total_votes[j] += voters[i].vote;
        }
    }

    printf("\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d\n", candidates[i].name, total_votes[i]);
    }

    return 0;
}