//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

candidate_t candidates[MAX_CANDIDATES];
int num_candidates;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", i+1, candidates[i].name);
    }
}

void vote(int candidate_number) {
    candidates[candidate_number-1].votes++;
}

void print_results() {
    printf("Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s - %d votes\n", i+1, candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    int num_voters = rand() % MAX_VOTERS + 1;

    printf("Welcome to the Electronic Voting System!\n");
    printf("There are %d candidates:\n", num_candidates);
    print_candidates();

    for (int i = 0; i < num_voters; i++) {
        int candidate_number = rand() % num_candidates + 1;
        vote(candidate_number);
    }

    printf("\nThe results are:\n");
    print_results();

    return 0;
}