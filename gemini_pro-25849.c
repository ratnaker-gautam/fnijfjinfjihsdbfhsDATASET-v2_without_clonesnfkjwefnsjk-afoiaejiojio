//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 100
#define MAX_VOTERS 1000

typedef struct {
    int id;
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    int id;
    char name[50];
    int voted_for;
} voter_t;

// Global variables
candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

// Function to add a candidate
void add_candidate(int id, char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    candidates[num_candidates].id = id;
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;

    num_candidates++;
}

// Function to add a voter
void add_voter(int id, char *name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    voters[num_voters].id = id;
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voted_for = -1;

    num_voters++;
}

// Function to cast a vote
void cast_vote(int voter_id, int candidate_id) {
    for (int i = 0; i < num_voters; i++) {
        if (voters[i].id == voter_id) {
            if (voters[i].voted_for != -1) {
                printf("Error: Voter has already voted.\n");
                return;
            }

            voters[i].voted_for = candidate_id;

            for (int j = 0; j < num_candidates; j++) {
                if (candidates[j].id == candidate_id) {
                    candidates[j].votes++;
                    break;
                }
            }

            break;
        }
    }
}

// Function to print the results
void print_results() {
    printf("Election Results:\n");

    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    int winner_id = -1;
    int max_votes = 0;

    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_id = candidates[i].id;
        }
    }

    printf("Winner: ");

    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].id == winner_id) {
            printf("%s\n", candidates[i].name);
            break;
        }
    }
}

// Main function
int main() {
    // Add candidates
    add_candidate(1, "John Doe");
    add_candidate(2, "Jane Smith");
    add_candidate(3, "Bob Jones");

    // Add voters
    add_voter(1, "Alice Johnson");
    add_voter(2, "Bob Smith");
    add_voter(3, "Carol Jones");

    // Cast votes
    cast_vote(1, 1);
    cast_vote(2, 2);
    cast_vote(3, 3);

    // Print results
    print_results();

    return 0;
}