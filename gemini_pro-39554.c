//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct candidate {
    char name[50];
    int votes;
} candidate;

// Define the structure of a voter
typedef struct voter {
    char name[50];
    int has_voted;
} voter;

// Initialize the candidates and voters
candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

// Get the name of a candidate
char *get_candidate_name(int candidate_index) {
    return candidates[candidate_index].name;
}

// Get the number of votes for a candidate
int get_candidate_votes(int candidate_index) {
    return candidates[candidate_index].votes;
}

// Increment the number of votes for a candidate
void increment_candidate_votes(int candidate_index) {
    candidates[candidate_index].votes++;
}

// Get the name of a voter
char *get_voter_name(int voter_index) {
    return voters[voter_index].name;
}

// Check if a voter has voted
int has_voter_voted(int voter_index) {
    return voters[voter_index].has_voted;
}

// Mark a voter as having voted
void mark_voter_as_voted(int voter_index) {
    voters[voter_index].has_voted = 1;
}

// Print the results of the election
void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the candidates
    strcpy(candidates[0].name, "Candidate A");
    candidates[0].votes = 0;

    strcpy(candidates[1].name, "Candidate B");
    candidates[1].votes = 0;

    strcpy(candidates[2].name, "Candidate C");
    candidates[2].votes = 0;

    // Initialize the voters
    strcpy(voters[0].name, "Voter A");
    voters[0].has_voted = 0;

    strcpy(voters[1].name, "Voter B");
    voters[1].has_voted = 0;

    strcpy(voters[2].name, "Voter C");
    voters[2].has_voted = 0;

    // Get the number of candidates and voters
    printf("Enter the number of candidates: ");
    scanf("%d", &num_candidates);

    printf("Enter the number of voters: ");
    scanf("%d", &num_voters);

    // Get the names of the candidates and voters
    for (int i = 0; i < num_candidates; i++) {
        printf("Enter the name of candidate %d: ", i + 1);
        scanf("%s", candidates[i].name);
    }

    for (int i = 0; i < num_voters; i++) {
        printf("Enter the name of voter %d: ", i + 1);
        scanf("%s", voters[i].name);
    }

    // Conduct the election
    while (1) {
        // Get the name of the voter who is voting
        char voter_name[50];
        printf("Enter the name of the voter who is voting: ");
        scanf("%s", voter_name);

        // Find the index of the voter
        int voter_index = -1;
        for (int i = 0; i < num_voters; i++) {
            if (strcmp(voters[i].name, voter_name) == 0) {
                voter_index = i;
                break;
            }
        }

        // Check if the voter has already voted
        if (has_voter_voted(voter_index)) {
            printf("Error: This voter has already voted.\n");
        } else {
            // Get the name of the candidate for whom the voter is voting
            char candidate_name[50];
            printf("Enter the name of the candidate for whom the voter is voting: ");
            scanf("%s", candidate_name);

            // Find the index of the candidate
            int candidate_index = -1;
            for (int i = 0; i < num_candidates; i++) {
                if (strcmp(candidates[i].name, candidate_name) == 0) {
                    candidate_index = i;
                    break;
                }
            }

            // Increment the number of votes for the candidate
            increment_candidate_votes(candidate_index);

            // Mark the voter as having voted
            mark_voter_as_voted(voter_index);
        }

        // Check if all voters have voted
        int all_voters_have_voted = 1;
        for (int i = 0; i < num_voters; i++) {
            if (!has_voter_voted(i)) {
                all_voters_have_voted = 0;
                break;
            }
        }

        if (all_voters_have_voted) {
            break;
        }
    }

    // Print the results of the election
    print_results();

    return 0;
}