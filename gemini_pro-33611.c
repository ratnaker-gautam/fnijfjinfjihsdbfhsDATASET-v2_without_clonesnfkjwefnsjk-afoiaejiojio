//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Candidate structure
typedef struct {
    char *name;
    int votes;
} Candidate;

// Voter structure
typedef struct {
    int id;
    int voted;
} Voter;

// List of candidates
Candidate candidates[] = {
    {"Alice", 0},
    {"Bob", 0},
    {"Charlie", 0}
};

// List of voters
Voter voters[] = {
    {1, 0},
    {2, 0},
    {3, 0},
    {4, 0},
    {5, 0}
};

// Get the total number of candidates
int get_num_candidates() {
    return sizeof(candidates) / sizeof(Candidate);
}

// Get the total number of voters
int get_num_voters() {
    return sizeof(voters) / sizeof(Voter);
}

// Cast a vote for a candidate
void cast_vote(int voter_id, int candidate_id) {
    // Check if the voter has already voted
    if (voters[voter_id - 1].voted) {
        printf("Error: Voter %d has already voted.\n", voter_id);
        return;
    }

    // Increment the vote count for the candidate
    candidates[candidate_id - 1].votes++;

    // Mark the voter as having voted
    voters[voter_id - 1].voted = 1;

    printf("Vote cast successfully.\n");
}

// Get the winner of the election
Candidate get_winner() {
    // Find the candidate with the most votes
    Candidate winner = candidates[0];
    for (int i = 1; i < get_num_candidates(); i++) {
        if (candidates[i].votes > winner.votes) {
            winner = candidates[i];
        }
    }

    return winner;
}

// Print the results of the election
void print_results() {
    // Get the winner of the election
    Candidate winner = get_winner();

    // Print the name of the winner
    printf("The winner of the election is %s.\n", winner.name);

    // Print the vote count for each candidate
    for (int i = 0; i < get_num_candidates(); i++) {
        printf("%s received %d votes.\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Cast some votes
    cast_vote(1, 1);
    cast_vote(2, 2);
    cast_vote(3, 3);
    cast_vote(4, 1);
    cast_vote(5, 2);

    // Print the results of the election
    print_results();

    return 0;
}