//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: careful
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of candidates and voters
#define NUM_CANDIDATES 5
#define NUM_VOTERS 10

// Define the candidate names
char *candidate_names[] = {"Alice", "Bob", "Carol", "Dave", "Eve"};

// Define the voter names
char *voter_names[] = {"Voter1", "Voter2", "Voter3", "Voter4", "Voter5", "Voter6", "Voter7", "Voter8", "Voter9", "Voter10"};

// Define the vote structure
typedef struct {
    char *voter_name;
    int candidate_id;
} Vote;

// Create an array of votes
Vote votes[NUM_VOTERS];

// Function to get the candidate ID from the candidate name
int get_candidate_id(char *candidate_name) {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (strcmp(candidate_name, candidate_names[i]) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to get the voter ID from the voter name
int get_voter_id(char *voter_name) {
    for (int i = 0; i < NUM_VOTERS; i++) {
        if (strcmp(voter_name, voter_names[i]) == 0) {
            return i;
        }
    }

    return -1;
}

// Function to cast a vote
void cast_vote(char *voter_name, char *candidate_name) {
    int voter_id = get_voter_id(voter_name);
    int candidate_id = get_candidate_id(candidate_name);

    if (voter_id == -1 || candidate_id == -1) {
        printf("Invalid voter or candidate name\n");
        return;
    }

    votes[voter_id].voter_name = voter_name;
    votes[voter_id].candidate_id = candidate_id;
}

// Function to count the votes
int count_votes(int candidate_id) {
    int count = 0;

    for (int i = 0; i < NUM_VOTERS; i++) {
        if (votes[i].candidate_id == candidate_id) {
            count++;
        }
    }

    return count;
}

// Function to print the results
void print_results() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidate_names[i], count_votes(i));
    }
}

// Main function
int main() {
    // Cast some votes
    cast_vote("Voter1", "Alice");
    cast_vote("Voter2", "Bob");
    cast_vote("Voter3", "Carol");
    cast_vote("Voter4", "Dave");
    cast_vote("Voter5", "Eve");
    cast_vote("Voter6", "Alice");
    cast_vote("Voter7", "Bob");
    cast_vote("Voter8", "Carol");
    cast_vote("Voter9", "Dave");
    cast_vote("Voter10", "Eve");

    // Print the results
    print_results();

    return 0;
}