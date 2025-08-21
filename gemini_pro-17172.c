//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int candidate_id;
    char *candidate_name;
    int num_votes;
} candidate_t;

typedef struct {
    int voter_id;
    char *voter_name;
    int candidate_id;
} vote_t;

int main() {
    // Create an array of candidates
    candidate_t candidates[] = {
        {1, "Alice", 0},
        {2, "Bob", 0},
        {3, "Charlie", 0}
    };

    // Create an array of votes
    vote_t votes[] = {
        {1, "John", 1},
        {2, "Mary", 2},
        {3, "Bob", 2}
    };

    // Initialize the number of candidates
    int num_candidates = sizeof(candidates) / sizeof(candidates[0]);

    // Initialize the number of votes
    int num_votes = sizeof(votes) / sizeof(votes[0]);

    // Count the votes for each candidate
    for (int i = 0; i < num_votes; i++) {
        for (int j = 0; j < num_candidates; j++) {
            if (votes[i].candidate_id == candidates[j].candidate_id) {
                candidates[j].num_votes++;
            }
        }
    }

    // Find the winning candidate
    int max_votes = 0;
    int winning_candidate_id = 0;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].num_votes > max_votes) {
            max_votes = candidates[i].num_votes;
            winning_candidate_id = candidates[i].candidate_id;
        }
    }

    // Print the results
    printf("The winner of the election is: %s\n", candidates[winning_candidate_id - 1].candidate_name);
    return 0;
}