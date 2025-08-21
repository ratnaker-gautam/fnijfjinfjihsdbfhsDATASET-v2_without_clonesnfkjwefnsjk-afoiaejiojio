//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the candidate struct
typedef struct {
    char name[50];
    int votes;
} candidate_t;

// Define the voter struct
typedef struct {
    char name[50];
    int voted;
} voter_t;

// Function to initialize the candidates
void init_candidates(candidate_t *candidates, int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }
}

// Function to initialize the voters
void init_voters(voter_t *voters, int num_voters) {
    for (int i = 0; i < num_voters; i++) {
        strcpy(voters[i].name, "");
        voters[i].voted = 0;
    }
}

// Function to get the candidate by name
candidate_t *get_candidate_by_name(candidate_t *candidates, int num_candidates, char *name) {
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return &candidates[i];
        }
    }
    return NULL;
}

// Function to get the voter by name
voter_t *get_voter_by_name(voter_t *voters, int num_voters, char *name) {
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return &voters[i];
        }
    }
    return NULL;
}

// Function to vote for a candidate
void vote(candidate_t *candidates, int num_candidates, voter_t *voter, char *candidate_name) {
    candidate_t *candidate = get_candidate_by_name(candidates, num_candidates, candidate_name);
    if (candidate != NULL) {
        candidate->votes++;
        voter->voted = 1;
    }
}

// Function to print the results of the election
void print_results(candidate_t *candidates, int num_candidates) {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Initialize the candidates
    candidate_t candidates[MAX_CANDIDATES];
    init_candidates(candidates, MAX_CANDIDATES);

    // Initialize the voters
    voter_t voters[MAX_VOTERS];
    init_voters(voters, MAX_VOTERS);

    // Get the number of candidates and voters
    int num_candidates;
    printf("Enter the number of candidates: ");
    scanf("%d", &num_candidates);

    int num_voters;
    printf("Enter the number of voters: ");
    scanf("%d", &num_voters);

    // Get the candidate names
    for (int i = 0; i < num_candidates; i++) {
        printf("Enter the name of candidate %d: ", i + 1);
        scanf("%s", candidates[i].name);
    }

    // Get the voter names
    for (int i = 0; i < num_voters; i++) {
        printf("Enter the name of voter %d: ", i + 1);
        scanf("%s", voters[i].name);
    }

    // Get the votes
    for (int i = 0; i < num_voters; i++) {
        char candidate_name[50];
        printf("Enter the name of the candidate %s voted for: ", voters[i].name);
        scanf("%s", candidate_name);

        vote(candidates, num_candidates, &voters[i], candidate_name);
    }

    // Print the results of the election
    print_results(candidates, num_candidates);

    return 0;
}