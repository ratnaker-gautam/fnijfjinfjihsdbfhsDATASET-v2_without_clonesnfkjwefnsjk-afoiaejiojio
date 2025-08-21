//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Define the number of candidates and voters
#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

// Define the data structures for the candidates and voters
typedef struct {
    char *name;
    int votes;
} candidate_t;

typedef struct {
    int candidate_id;
} voter_t;

// Create an array of candidates and voters
candidate_t candidates[NUM_CANDIDATES];
voter_t voters[NUM_VOTERS];

// Initialize the candidates and voters
void initialize_candidates() {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        candidates[i].name = (char *)malloc(sizeof(char) * 20);
        candidates[i].votes = 0;
    }
}

void initialize_voters() {
    for (int i = 0; i < NUM_VOTERS; i++) {
        voters[i].candidate_id = -1;
    }
}

// Get the vote from a voter
int get_vote() {
    int candidate_id;
    printf("Enter the candidate ID (1-%d): ", NUM_CANDIDATES);
    scanf("%d", &candidate_id);
    return candidate_id;
}

// Cast a vote for a candidate
void cast_vote(int candidate_id) {
    candidates[candidate_id - 1].votes++;
}

// Print the results of the election
void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the candidates and voters
    initialize_candidates();
    initialize_voters();

    // Get the votes from the voters
    for (int i = 0; i < NUM_VOTERS; i++) {
        int candidate_id = get_vote();
        cast_vote(candidate_id);
    }

    // Print the results of the election
    print_results();

    return 0;
}