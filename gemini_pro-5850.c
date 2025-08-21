//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
    char name[50];
    int votes;
} candidate;

// Define the structure of a voter
typedef struct {
    char name[50];
    int has_voted;
} voter;

// Declare the array of candidates and voters
candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

// Initialize the array of candidates and voters
void initialize() {
    // Initialize the candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].name, "");
        voters[i].has_voted = 0;
    }
}

// Add a candidate to the array of candidates
void add_candidate(char *name) {
    // Find the first empty slot in the array of candidates
    int i = 0;
    while (i < MAX_CANDIDATES && strcmp(candidates[i].name, "") != 0) {
        i++;
    }

    // If there is an empty slot, add the candidate to the array
    if (i < MAX_CANDIDATES) {
        strcpy(candidates[i].name, name);
        candidates[i].votes = 0;
    } else {
        printf("Error: The maximum number of candidates has been reached.\n");
    }
}

// Add a voter to the array of voters
void add_voter(char *name) {
    // Find the first empty slot in the array of voters
    int i = 0;
    while (i < MAX_VOTERS && strcmp(voters[i].name, "") != 0) {
        i++;
    }

    // If there is an empty slot, add the voter to the array
    if (i < MAX_VOTERS) {
        strcpy(voters[i].name, name);
        voters[i].has_voted = 0;
    } else {
        printf("Error: The maximum number of voters has been reached.\n");
    }
}

// Get the index of a candidate in the array of candidates
int get_candidate_index(char *name) {
    // Find the index of the candidate in the array of candidates
    int i = 0;
    while (i < MAX_CANDIDATES && strcmp(candidates[i].name, name) != 0) {
        i++;
    }

    // If the candidate is found, return the index
    if (i < MAX_CANDIDATES) {
        return i;
    } else {
        return -1;
    }
}

// Get the index of a voter in the array of voters
int get_voter_index(char *name) {
    // Find the index of the voter in the array of voters
    int i = 0;
    while (i < MAX_VOTERS && strcmp(voters[i].name, name) != 0) {
        i++;
    }

    // If the voter is found, return the index
    if (i < MAX_VOTERS) {
        return i;
    } else {
        return -1;
    }
}

// Vote for a candidate
void vote(char *voter_name, char *candidate_name) {
    // Get the index of the voter and the candidate
    int voter_index = get_voter_index(voter_name);
    int candidate_index = get_candidate_index(candidate_name);

    // If the voter and the candidate are found, and the voter has not already voted, increment the candidate's vote count and mark the voter as having voted
    if (voter_index != -1 && candidate_index != -1 && voters[voter_index].has_voted == 0) {
        candidates[candidate_index].votes++;
        voters[voter_index].has_voted = 1;
    } else {
        printf("Error: The voter or the candidate is not valid, or the voter has already voted.\n");
    }
}

// Print the results of the election
void print_results() {
    // Print the name and vote count of each candidate
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, "") != 0) {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }

    // Find the winner of the election
    int max_votes = 0;
    char winner[50];
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, "") != 0 && candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            strcpy(winner, candidates[i].name);
        }
    }

    // Print the name of the winner
    printf("The winner of the election is %s.\n", winner);
}

// Main function
int main() {
    // Initialize the array of candidates and voters
    initialize();

    // Add some candidates to the array of candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Carol");

    // Add some voters to the array of voters
    add_voter("John");
    add_voter("Mary");
    add_voter("Tom");

    // Vote for some candidates
    vote("John", "Alice");
    vote("Mary", "Bob");
    vote("Tom", "Carol");

    // Print the results of the election
    print_results();

    return 0;
}