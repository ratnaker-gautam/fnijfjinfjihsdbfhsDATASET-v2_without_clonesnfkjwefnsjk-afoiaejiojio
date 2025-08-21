//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 1000

// Structure to represent a candidate
struct candidate {
    char name[50];
    int votes;
};

// Function to compare two candidates based on their vote count
int compare_candidates(const void *a, const void *b) {
    const struct candidate *candidate_a = a;
    const struct candidate *candidate_b = b;

    if (candidate_a->votes > candidate_b->votes) {
        return -1;
    } else if (candidate_a->votes < candidate_b->votes) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the voting results
void print_results(struct candidate candidates[NUM_CANDIDATES]) {
    printf("Voting Results:\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Initialize the candidates
    struct candidate candidates[NUM_CANDIDATES] = {{"Alice", 0}, {"Bob", 0}, {"Charlie", 0}, {"David", 0}, {"Eve", 0}};

    // Simulate the voting process
    int votes_cast = 0;
    while (votes_cast < NUM_VOTERS) {
        int candidate_index = rand() % NUM_CANDIDATES;
        candidates[candidate_index].votes++;
        votes_cast++;
    }

    // Sort the candidates by their vote count
    qsort(candidates, NUM_CANDIDATES, sizeof(struct candidate), compare_candidates);

    // Print the voting results
    print_results(candidates);

    return 0;
}