//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 50

// Struct for candidate information
typedef struct {
    char name[50];
    int votes;
} candidate;

// Initialize candidates array with zero votes
void init_candidates(candidate candidates[MAX_CANDIDATES]) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }
}

// Validate voter input and cast vote
bool vote(candidate candidates[MAX_CANDIDATES], int *num_voters, char voter_name[50]) {
    int candidate_index = -1;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, "") == 0) {
            printf("Invalid candidate: %s\n", voter_name);
            return false;
        }
        if (strcmp(candidates[i].name, voter_name) == 0) {
            candidate_index = i;
            break;
        }
    }

    if (candidate_index == -1) {
        printf("Invalid voter: %s\n", voter_name);
        return false;
    }

    candidates[candidate_index].votes++;
    (*num_voters)++;
    return true;
}

// Display candidate information and vote counts
void display_results(const candidate candidates[MAX_CANDIDATES], int num_voters) {
    printf("\nCandidate Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] != '\0') {
            printf("%s: %d votes (%d% voters)\n", candidates[i].name, candidates[i].votes, (int)(candidates[i].votes * 100 / num_voters));
        }
    }
}

int main() {
    candidate candidates[MAX_CANDIDATES];
    int num_voters = 0;

    // Initialize candidates and welcome user
    init_candidates(candidates);
    printf("\nWelcome to the Electronic Voting System!\n");

    // Allow voters to cast their votes
    for (int i = 0; i < MAX_VOTERS; i++) {
        char voter_name[50];
        printf("\nVoter %d, please enter your name: ", i+1);
        scanf("%s", voter_name);
        bool vote_success = vote(candidates, &num_voters, voter_name);
        if (!vote_success) {
            printf("Invalid voter or candidate. Skipping this vote.\n");
        }
    }

    // Display final results
    printf("\nThank you for participating in the election!\n");
    display_results(candidates, num_voters);

    return 0;
}