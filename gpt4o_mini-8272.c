//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int has_voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int candidate_count = 0;
int voter_count = 0;

void add_candidate(const char* name) {
    if (candidate_count < MAX_CANDIDATES) {
        strncpy(candidates[candidate_count].name, name, MAX_NAME_LENGTH);
        candidates[candidate_count].votes = 0;
        candidate_count++;
        printf("Candidate '%s' added.\n", name);
    } else {
        printf("Cannot add more candidates. Maximum reached.\n");
    }
}

void register_voter(const char* name) {
    if (voter_count < MAX_VOTERS) {
        strncpy(voters[voter_count].name, name, MAX_NAME_LENGTH);
        voters[voter_count].has_voted = 0;
        voter_count++;
        printf("Voter '%s' registered.\n", name);
    } else {
        printf("Cannot register more voters. Maximum reached.\n");
    }
}

int find_voter(const char* name) {
    for (int i = 0; i < voter_count; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int find_candidate(const char* name) {
    for (int i = 0; i < candidate_count; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void cast_vote(const char* voter_name, const char* candidate_name) {
    int voter_index = find_voter(voter_name);
    int candidate_index = find_candidate(candidate_name);

    if (voter_index == -1) {
        printf("Voter '%s' not registered.\n", voter_name);
        return;
    }

    if (voters[voter_index].has_voted) {
        printf("Voter '%s' has already voted.\n", voter_name);
        return;
    }

    if (candidate_index == -1) {
        printf("Candidate '%s' does not exist.\n", candidate_name);
        return;
    }

    candidates[candidate_index].votes++;
    voters[voter_index].has_voted = 1;
    printf("Vote cast for '%s' by '%s'.\n", candidate_name, voter_name);
}

void display_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < candidate_count; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void display_voters() {
    printf("\nRegistered Voters:\n");
    for (int i = 0; i < voter_count; i++) {
        printf("%s: %s\n", voters[i].name, voters[i].has_voted ? "Voted" : "Not Voted");
    }
}

int main() {
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    register_voter("John");
    register_voter("Doe");
    register_voter("Jane");

    cast_vote("John", "Alice");
    cast_vote("Doe", "Charlie");
    cast_vote("Jane", "Alice");
    cast_vote("John", "Bob"); // Should not allow

    display_results();
    display_voters();

    return 0;
}