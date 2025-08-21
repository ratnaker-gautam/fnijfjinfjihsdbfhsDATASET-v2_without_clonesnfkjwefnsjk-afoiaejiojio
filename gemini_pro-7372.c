//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates
#define MAX_CANDIDATES 10

// Define the maximum number of voters
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
    char name[50];
    int votes;
} candidate;

// Define the structure of a voter
typedef struct {
    int id;
    int voted;
} voter;

// Define the array of candidates
candidate candidates[MAX_CANDIDATES];

// Define the array of voters
voter voters[MAX_VOTERS];

// Initialize the system
void init() {
    // Initialize the candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].id = 0;
        voters[i].voted = 0;
    }
}

// Add a candidate
void add_candidate(char *name) {
    // Find the first empty slot in the array of candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, "") == 0) {
            // Copy the candidate's name into the array
            strcpy(candidates[i].name, name);

            // Return from the function
            return;
        }
    }

    // If there are no empty slots, print an error message
    printf("Error: cannot add candidate. The maximum number of candidates has been reached.\n");
}

// Add a voter
void add_voter(int id) {
    // Find the first empty slot in the array of voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].id == 0) {
            // Set the voter's ID
            voters[i].id = id;

            // Return from the function
            return;
        }
    }

    // If there are no empty slots, print an error message
    printf("Error: cannot add voter. The maximum number of voters has been reached.\n");
}

// Vote for a candidate
void vote(int voter_id, char *candidate_name) {
    // Find the voter by their ID
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].id == voter_id) {
            // Check if the voter has already voted
            if (voters[i].voted == 1) {
                // Print an error message
                printf("Error: voter has already voted.\n");

                // Return from the function
                return;
            }

            // Find the candidate by their name
            for (int j = 0; j < MAX_CANDIDATES; j++) {
                if (strcmp(candidates[j].name, candidate_name) == 0) {
                    // Increment the candidate's vote count
                    candidates[j].votes++;

                    // Set the voter's voted flag to 1
                    voters[i].voted = 1;

                    // Return from the function
                    return;
                }
            }

            // If the candidate is not found, print an error message
            printf("Error: candidate not found.\n");

            // Return from the function
            return;
        }
    }

    // If the voter is not found, print an error message
    printf("Error: voter not found.\n");
}

// Print the results of the election
void print_results() {
    // Print the header
    printf("Election Results:\n\n");

    // Print the candidates and their vote counts
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Find the winner
    int max_votes = 0;
    char *winner = "";
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner = candidates[i].name;
        }
    }

    // Print the winner
    printf("\nWinner: %s\n", winner);
}

// Main function
int main() {
    // Initialize the system
    init();

    // Add some candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Add some voters
    add_voter(1);
    add_voter(2);
    add_voter(3);

    // Vote for some candidates
    vote(1, "Alice");
    vote(2, "Bob");
    vote(3, "Charlie");

    // Print the results of the election
    print_results();

    return 0;
}