//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the number of candidates
#define NUM_CANDIDATES 5

// Define the maximum number of votes per candidate
#define MAX_VOTES 100

// Define the structure of a candidate
typedef struct {
    char name[50];
    int votes;
} candidate;

// Define the structure of a vote
typedef struct {
    int candidate_id;
    time_t timestamp;
} vote;

// Define the array of candidates
candidate candidates[NUM_CANDIDATES];

// Define the array of votes
vote votes[MAX_VOTES];

// Initialize the candidates
void initialize_candidates() {
    strcpy(candidates[0].name, "John Smith");
    strcpy(candidates[1].name, "Jane Doe");
    strcpy(candidates[2].name, "Bob Johnson");
    strcpy(candidates[3].name, "Alice Wilson");
    strcpy(candidates[4].name, "Tom Brown");

    for (int i = 0; i < NUM_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

// Initialize the votes
void initialize_votes() {
    for (int i = 0; i < MAX_VOTES; i++) {
        votes[i].candidate_id = -1;
        votes[i].timestamp = 0;
    }
}

// Cast a vote for a candidate
void cast_vote(int candidate_id) {
    // Check if the candidate is valid
    if (candidate_id < 0 || candidate_id >= NUM_CANDIDATES) {
        printf("Invalid candidate ID\n");
        return;
    }

    // Check if the vote has already been cast
    for (int i = 0; i < MAX_VOTES; i++) {
        if (votes[i].candidate_id == candidate_id) {
            printf("Vote has already been cast\n");
            return;
        }
    }

    // Cast the vote
    votes[0].candidate_id = candidate_id;
    votes[0].timestamp = time(NULL);

    // Increment the candidate's vote count
    candidates[candidate_id].votes++;
}

// Count the votes
void count_votes() {
    int total_votes = 0;

    for (int i = 0; i < NUM_CANDIDATES; i++) {
        total_votes += candidates[i].votes;
    }

    printf("Total votes: %d\n", total_votes);

    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes (%.2f%%)\n", candidates[i].name, candidates[i].votes, (float)candidates[i].votes / total_votes * 100);
    }
}

// Print the results
void print_results() {
    int winner_id = -1;
    int max_votes = 0;

    for (int i = 0; i < NUM_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            winner_id = i;
            max_votes = candidates[i].votes;
        }
    }

    printf("The winner is: %s\n", candidates[winner_id].name);
}

// Main function
int main() {
    // Initialize the candidates and votes
    initialize_candidates();
    initialize_votes();

    // Cast some votes
    cast_vote(0);
    cast_vote(1);
    cast_vote(2);
    cast_vote(3);
    cast_vote(4);

    // Count the votes
    count_votes();

    // Print the results
    print_results();

    return 0;
}