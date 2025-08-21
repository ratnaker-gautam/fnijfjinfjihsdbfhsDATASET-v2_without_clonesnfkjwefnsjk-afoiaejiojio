//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: accurate
/*
 * C Electronic Voting System Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    char password[50];
} Voter;

void print_candidates(Candidate *candidates, int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void print_voters(Voter *voters, int num_voters) {
    for (int i = 0; i < num_voters; i++) {
        printf("%s: %s\n", voters[i].name, voters[i].password);
    }
}

void update_votes(Candidate *candidates, int num_candidates, Voter *voters, int num_voters) {
    for (int i = 0; i < num_voters; i++) {
        for (int j = 0; j < num_candidates; j++) {
            if (strcmp(voters[i].name, candidates[j].name) == 0) {
                candidates[j].votes++;
                break;
            }
        }
    }
}

int main() {
    // Initialize candidates
    Candidate candidates[MAX_CANDIDATES] = {
        {"John Doe", 0},
        {"Jane Doe", 0},
        {"Bob Smith", 0},
        {"Alice Johnson", 0},
        {"Tom Peterson", 0},
        {"Jill Brown", 0},
        {"Mike Davis", 0},
        {"Lily Chen", 0},
        {"Samantha Lee", 0},
        {"Kyle White", 0}
    };

    // Initialize voters
    Voter voters[MAX_VOTERS] = {
        {"John Doe", "password1"},
        {"Jane Doe", "password2"},
        {"Bob Smith", "password3"},
        {"Alice Johnson", "password4"},
        {"Tom Peterson", "password5"},
        {"Jill Brown", "password6"},
        {"Mike Davis", "password7"},
        {"Lily Chen", "password8"},
        {"Samantha Lee", "password9"},
        {"Kyle White", "password10"}
    };

    // Update votes
    update_votes(candidates, MAX_CANDIDATES, voters, MAX_VOTERS);

    // Print candidates
    print_candidates(candidates, MAX_CANDIDATES);

    // Print voters
    print_voters(voters, MAX_VOTERS);

    return 0;
}