//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    int id;
    char *name;
    int num_votes;
} Candidate;

typedef struct {
    int id;
    char *name;
} Voter;

void print_candidates(Candidate *candidates, int num_candidates) {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", candidates[i].id, candidates[i].name);
    }
}

void print_voters(Voter *voters, int num_voters) {
    printf("Voters:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("%d. %s\n", voters[i].id, voters[i].name);
    }
}

int get_candidate_index_by_id(Candidate *candidates, int num_candidates, int id) {
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].id == id) {
            return i;
        }
    }
    return -1;
}

int get_voter_index_by_id(Voter *voters, int num_voters, int id) {
    for (int i = 0; i < num_voters; i++) {
        if (voters[i].id == id) {
            return i;
        }
    }
    return -1;
}

bool is_valid_vote(int candidate_id, Candidate *candidates, int num_candidates) {
    int candidate_index = get_candidate_index_by_id(candidates, num_candidates, candidate_id);
    return candidate_index != -1;
}

void cast_vote(int candidate_id, Candidate *candidates, int num_candidates, int voter_id, Voter *voters, int num_voters) {
    if (!is_valid_vote(candidate_id, candidates, num_candidates)) {
        printf("Invalid vote: candidate %d does not exist.\n", candidate_id);
        return;
    }

    int candidate_index = get_candidate_index_by_id(candidates, num_candidates, candidate_id);
    int voter_index = get_voter_index_by_id(voters, num_voters, voter_id);

    if (voter_index == -1) {
        printf("Invalid vote: voter %d does not exist.\n", voter_id);
        return;
    }

    candidates[candidate_index].num_votes++;
}

void print_results(Candidate *candidates, int num_candidates) {
    printf("Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s: %d votes\n", candidates[i].id, candidates[i].name, candidates[i].num_votes);
    }
}

int main() {
    // Initialize the candidates
    Candidate candidates[] = {
        {1, "Alice", 0},
        {2, "Bob", 0},
        {3, "Carol", 0},
        {4, "Dave", 0},
        {5, "Eve", 0},
    };
    int num_candidates = sizeof(candidates) / sizeof(candidates[0]);

    // Initialize the voters
    Voter voters[] = {
        {1, "John"},
        {2, "Mary"},
        {3, "Bob"},
        {4, "Alice"},
        {5, "Carol"},
    };
    int num_voters = sizeof(voters) / sizeof(voters[0]);

    // Print the candidates and voters
    print_candidates(candidates, num_candidates);
    printf("\n");
    print_voters(voters, num_voters);
    printf("\n");

    // Cast some votes
    cast_vote(1, candidates, num_candidates, 1, voters, num_voters);
    cast_vote(2, candidates, num_candidates, 2, voters, num_voters);
    cast_vote(3, candidates, num_candidates, 3, voters, num_voters);
    cast_vote(4, candidates, num_candidates, 4, voters, num_voters);
    cast_vote(5, candidates, num_candidates, 5, voters, num_voters);

    // Print the results
    printf("\n");
    print_results(candidates, num_candidates);

    return 0;
}