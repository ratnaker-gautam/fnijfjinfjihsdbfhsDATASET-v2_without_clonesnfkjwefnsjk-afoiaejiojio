//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[100];
    int votes;
} candidate_t;

typedef struct {
    char name[100];
    int voted;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

void init_candidates() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
        sprintf(candidates[i].name, "Candidate %d", i + 1);
    }
}

void init_voters() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].voted = 0;
        sprintf(voters[i].name, "Voter %d", i + 1);
    }
}

void print_candidates() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s - %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void print_voters() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        printf("%s - %s\n", voters[i].name, voters[i].voted? "voted" : "not voted");
    }
}

int main() {
    srand(time(NULL));
    init_candidates();
    init_voters();

    int num_candidates = rand() % MAX_CANDIDATES + 1;
    int num_voters = rand() % MAX_VOTERS + 1;

    printf("Welcome to the Electronic Voting System!\n");
    printf("There are %d candidates:\n", num_candidates);
    print_candidates();

    printf("\n%d voters will participate in this election:\n", num_voters);
    print_voters();

    int i;
    for (i = 0; i < num_voters; i++) {
        int candidate = rand() % num_candidates;
        voters[i].voted = 1;
        candidates[candidate].votes++;
    }

    printf("\nThe results of the election are:\n");
    print_candidates();

    return 0;
}