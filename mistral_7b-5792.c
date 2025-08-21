//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[20];
    int vote;
} Candidate;

void initialize_candidates(Candidate candidates[MAX_CANDIDATES]);
void print_candidates(Candidate candidates[MAX_CANDIDATES]);
void cast_vote(Candidate *candidates, int voter_id, int candidate_id);
void count_votes(Candidate candidates[MAX_CANDIDATES]);

Candidate candidates[MAX_CANDIDATES];
bool candidates_filled[MAX_CANDIDATES] = {false};
int num_candidates = 0;
int total_voters = 0;

int main() {
    initialize_candidates(candidates);
    int choice;

    while (true) {
        print_candidates(candidates);
        printf("1. Cast Vote\n");
        printf("2. Count Votes\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (num_candidates < MAX_CANDIDATES) {
                    printf("Enter Candidate Name: ");
                    scanf("%s", candidates[num_candidates].name);
                    cast_vote(candidates, total_voters++, num_candidates);
                    num_candidates++;
                } else {
                    printf("Maximum number of candidates reached.\n");
                }
                break;
            case 2:
                count_votes(candidates);
                break;
            case 3:
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

void initialize_candidates(Candidate candidates[]) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].vote = 0;
    }
}

void print_candidates(Candidate candidates[]) {
    printf("\nList of Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

void cast_vote(Candidate *candidates, int voter_id, int candidate_id) {
    candidates[candidate_id].vote |= (1 << voter_id);
}

void count_votes(Candidate candidates[]) {
    int total_votes = 0;

    printf("\nCounting Votes...\n");
    for (int i = 0; i < num_candidates; i++) {
        total_votes += __builtin_popcount(candidates[i].vote);
        printf("%s received %d votes.\n", candidates[i].name, total_votes);
    }
}