//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a candidate
typedef struct candidate {
    char name[50];
    int votes;
} candidate_t;

// Array of candidates
candidate_t candidates[4];

// Function to initialize the candidates
void init_candidates() {
    strcpy(candidates[0].name, "Ada Lovelace");
    candidates[0].votes = 0;
    strcpy(candidates[1].name, "Grace Hopper");
    candidates[1].votes = 0;
    strcpy(candidates[2].name, "Marie Curie");
    candidates[2].votes = 0;
    strcpy(candidates[3].name, "Rosalind Franklin");
    candidates[3].votes = 0;
}

// Function to get the number of candidates
int get_num_candidates() {
    return sizeof(candidates) / sizeof(candidate_t);
}

// Function to get the candidate by index
candidate_t get_candidate_by_index(int index) {
    if (index < 0 || index >= get_num_candidates()) {
        printf("Invalid index: %d\n", index);
        exit(1);
    }
    return candidates[index];
}

// Function to get the candidate by name
candidate_t get_candidate_by_name(char *name) {
    for (int i = 0; i < get_num_candidates(); i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return candidates[i];
        }
    }
    printf("Candidate not found: %s\n", name);
    exit(1);
}

// Function to cast a vote for a candidate
void cast_vote(char *name) {
    candidate_t candidate = get_candidate_by_name(name);
    candidate.votes++;
}

// Function to print the results of the election
void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < get_num_candidates(); i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the candidates
    init_candidates();

    // Get the number of voters
    int num_voters;
    printf("Enter the number of voters: ");
    scanf("%d", &num_voters);

    // Get the votes from the voters
    for (int i = 0; i < num_voters; i++) {
        char name[50];
        printf("Enter the name of the candidate you want to vote for: ");
        scanf("%s", name);
        cast_vote(name);
    }

    // Print the results of the election
    print_results();

    return 0;
}