//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    bool has_voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char *name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char *name) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].has_voted = false;
    num_voters++;
}

int get_candidate_index(char *name) {
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int get_voter_index(char *name) {
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

bool vote(char *voter_name, char *candidate_name) {
    int voter_index = get_voter_index(voter_name);
    if (voter_index == -1) {
        return false;
    }

    if (voters[voter_index].has_voted) {
        return false;
    }

    int candidate_index = get_candidate_index(candidate_name);
    if (candidate_index == -1) {
        return false;
    }

    candidates[candidate_index].votes++;
    voters[voter_index].has_voted = true;
    return true;
}

void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Add candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Add voters
    add_voter("John");
    add_voter("Mary");
    add_voter("Tom");

    // Vote
    vote("John", "Alice");
    vote("Mary", "Bob");
    vote("Tom", "Charlie");

    // Print results
    print_results();

    return EXIT_SUCCESS;
}