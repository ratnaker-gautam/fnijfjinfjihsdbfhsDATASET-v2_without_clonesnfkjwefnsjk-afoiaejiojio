//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

// Surprise! This is a unique Electronic Voting System (EVS) example program.

// Define the number of candidates and voters.
#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

// Define the data structures for the candidates and voters.
typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int id;
    int voted;
} Voter;

// Declare the arrays of candidates and voters.
Candidate candidates[NUM_CANDIDATES];
Voter voters[NUM_VOTERS];

// Initialize the candidates and voters.
void initialize_candidates_and_voters() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        strcpy(candidates[i].name, "Candidate ");
        candidates[i].votes = 0;
    }

    for (int i = 0; i < NUM_VOTERS; i++) {
        voters[i].id = i;
        voters[i].voted = 0;
    }
}

// Get the vote from a voter.
int get_vote_from_voter(Voter *voter) {
    int vote;

    printf("Enter your vote (1-%d): ", NUM_CANDIDATES);
    scanf("%d", &vote);

    return vote;
}

// Cast the vote for a candidate.
void cast_vote_for_candidate(Candidate *candidate, int vote) {
    candidate->votes++;
}

// Tally the votes.
void tally_votes() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Determine the winner.
Candidate *determine_winner() {
    Candidate *winner = NULL;
    int max_votes = 0;

    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            winner = &candidates[i];
            max_votes = candidates[i].votes;
        }
    }

    return winner;
}

// Print the winner.
void print_winner(Candidate *winner) {
    printf("The winner is %s with %d votes.\n", winner->name, winner->votes);
}

// Main function.
int main() {
    // Initialize the candidates and voters.
    initialize_candidates_and_voters();

    // Get the votes from the voters.
    for (int i = 0; i < NUM_VOTERS; i++) {
        if (!voters[i].voted) {
            int vote = get_vote_from_voter(&voters[i]);
            cast_vote_for_candidate(&candidates[vote - 1], vote);
            voters[i].voted = 1;
        }
    }

    // Tally the votes.
    tally_votes();

    // Determine the winner.
    Candidate *winner = determine_winner();

    // Print the winner.
    print_winner(winner);

    return 0;
}