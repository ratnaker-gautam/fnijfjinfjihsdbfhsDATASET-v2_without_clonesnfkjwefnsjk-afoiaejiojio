//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the data structures for the candidates and voters
typedef struct candidate {
    char name[50];
    int votes;
} candidate;

typedef struct voter {
    int id;
    int voted;
} voter;

// Define the global variables
candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int num_candidates;
int num_voters;

// Initialize the electronic voting system
void init_voting_system() {
    // Initialize the candidates
    strcpy(candidates[0].name, "Candidate 1");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Candidate 2");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Candidate 3");
    candidates[2].votes = 0;

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].id = i + 1;
        voters[i].voted = 0;
    }

    // Set the number of candidates and voters
    num_candidates = 3;
    num_voters = MAX_VOTERS;
}

// Print the candidates and their votes
void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s - Votes: %d\n", i + 1, candidates[i].name, candidates[i].votes);
    }
}

// Print the voters and their voting status
void print_voters() {
    printf("Voters:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("%d. Voter ID: %d - Voted: %d\n", i + 1, voters[i].id, voters[i].voted);
    }
}

// Allow a voter to vote for a candidate
void vote(int voter_id, int candidate_id) {
    // Check if the voter has already voted
    if (voters[voter_id - 1].voted == 1) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    // Check if the candidate is valid
    if (candidate_id < 1 || candidate_id > num_candidates) {
        printf("Error: Invalid candidate ID.\n");
        return;
    }

    // Increment the vote count for the candidate
    candidates[candidate_id - 1].votes++;

    // Mark the voter as having voted
    voters[voter_id - 1].voted = 1;

    printf("Vote recorded.\n");
}

// Find the winning candidate
int find_winner() {
    int max_votes = 0;
    int winner_id = -1;

    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_id = i;
        }
    }

    return winner_id;
}

// Print the winner of the election
void print_winner() {
    int winner_id = find_winner();

    if (winner_id == -1) {
        printf("Error: No winner found.\n");
        return;
    }

    printf("Winner: %s\n", candidates[winner_id].name);
}

// Main function
int main() {
    // Initialize the electronic voting system
    init_voting_system();

    // Print the candidates and their votes
    print_candidates();

    // Print the voters and their voting status
    print_voters();

    // Allow a voter to vote for a candidate
    vote(1, 1);
    vote(2, 2);
    vote(3, 3);

    // Print the candidates and their votes
    print_candidates();

    // Print the voters and their voting status
    print_voters();

    // Find the winning candidate
    int winner_id = find_winner();

    // Print the winner of the election
    print_winner();

    return 0;
}