//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store candidate details
typedef struct candidate {
    char *name;
    int votes;
} candidate_t;

// Structure to store election details
typedef struct election {
    int num_candidates;
    candidate_t *candidates;
    int num_voters;
    int *votes;
} election_t;

// Function to create a new election
election_t *create_election(int num_candidates) {
    election_t *election = malloc(sizeof(election_t));
    if (election == NULL) {
        return NULL;
    }

    election->num_candidates = num_candidates;
    election->candidates = malloc(sizeof(candidate_t) * num_candidates);
    if (election->candidates == NULL) {
        free(election);
        return NULL;
    }

    election->num_voters = 0;
    election->votes = NULL;

    return election;
}

// Function to add a candidate to an election
int add_candidate(election_t *election, char *name) {
    if (election->num_candidates == 0) {
        election->candidates = malloc(sizeof(candidate_t));
        if (election->candidates == NULL) {
            return -1;
        }
    } else {
        election->candidates = realloc(election->candidates, sizeof(candidate_t) * (election->num_candidates + 1));
        if (election->candidates == NULL) {
            return -1;
        }
    }

    election->candidates[election->num_candidates].name = strdup(name);
    election->candidates[election->num_candidates].votes = 0;

    election->num_candidates++;

    return 0;
}

// Function to vote for a candidate in an election
int vote(election_t *election, int candidate_index) {
    if (candidate_index < 0 || candidate_index >= election->num_candidates) {
        return -1;
    }

    if (election->votes == NULL) {
        election->votes = malloc(sizeof(int) * election->num_candidates);
        if (election->votes == NULL) {
            return -1;
        }
    }

    election->votes[candidate_index]++;

    return 0;
}

// Function to get the winner of an election
candidate_t *get_winner(election_t *election) {
    int max_votes = 0;
    int winner_index = -1;

    for (int i = 0; i < election->num_candidates; i++) {
        if (election->candidates[i].votes > max_votes) {
            max_votes = election->candidates[i].votes;
            winner_index = i;
        }
    }

    if (winner_index == -1) {
        return NULL;
    }

    return &election->candidates[winner_index];
}

// Function to print the results of an election
void print_results(election_t *election) {
    printf("Election results:\n");
    for (int i = 0; i < election->num_candidates; i++) {
        printf("%s: %d votes\n", election->candidates[i].name, election->candidates[i].votes);
    }

    candidate_t *winner = get_winner(election);
    if (winner == NULL) {
        printf("No winner!\n");
    } else {
        printf("Winner: %s\n", winner->name);
    }
}

// Function to free the memory allocated for an election
void free_election(election_t *election) {
    for (int i = 0; i < election->num_candidates; i++) {
        free(election->candidates[i].name);
    }
    free(election->candidates);
    free(election->votes);
    free(election);
}

int main() {
    // Create a new election with 3 candidates
    election_t *election = create_election(3);

    // Add candidates to the election
    add_candidate(election, "Alice");
    add_candidate(election, "Bob");
    add_candidate(election, "Charlie");

    // Vote for candidates
    vote(election, 0);
    vote(election, 1);
    vote(election, 2);

    // Print the results of the election
    print_results(election);

    // Free the memory allocated for the election
    free_election(election);

    return 0;
}