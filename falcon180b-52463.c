//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTER_NAME_LENGTH 50

typedef struct {
    char name[MAX_VOTER_NAME_LENGTH];
    int voter_id;
} Voter;

typedef struct {
    char name[MAX_VOTER_NAME_LENGTH];
    int votes;
} Candidate;

void initialize_voters(Voter* voters, int num_voters) {
    for (int i = 0; i < num_voters; i++) {
        voters[i].voter_id = i + 1;
        printf("Enter the name of voter %d: ", i + 1);
        scanf("%s", voters[i].name);
    }
}

void initialize_candidates(Candidate* candidates, int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        printf("Enter the name of candidate %d: ", i + 1);
        scanf("%s", candidates[i].name);
        candidates[i].votes = 0;
    }
}

void print_candidates(Candidate* candidates, int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s: %d votes\n", i + 1, candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int num_voters, num_candidates;
    printf("Enter the number of voters: ");
    scanf("%d", &num_voters);
    Voter voters[num_voters];
    initialize_voters(voters, num_voters);

    printf("Enter the number of candidates: ");
    scanf("%d", &num_candidates);
    Candidate candidates[num_candidates];
    initialize_candidates(candidates, num_candidates);

    int votes_cast = 0;
    while (votes_cast < num_voters) {
        printf("\nVoter %d, please cast your vote:\n", votes_cast + 1);
        print_candidates(candidates, num_candidates);
        printf("Enter the number of the candidate you wish to vote for: ");
        scanf("%d", &candidates[votes_cast].votes);
        candidates[votes_cast].votes++;
        votes_cast++;
    }

    print_candidates(candidates, num_candidates);
    return 0;
}