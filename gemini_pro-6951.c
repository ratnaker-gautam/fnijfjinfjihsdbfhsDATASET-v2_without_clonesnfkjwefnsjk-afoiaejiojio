//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: medieval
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
    int voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char *name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Too many candidates.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char *name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Too many voters.\n");
        return;
    }

    strcpy(voters[num_voters].name, name);
    voters[num_voters].voted = 0;
    num_voters++;
}

void vote(char *voter_name, char *candidate_name) {
    int i, j;

    for (i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, candidate_name) == 0) {
            break;
        }
    }

    if (i == num_candidates) {
        printf("Error: Candidate not found.\n");
        return;
    }

    for (j = 0; j < num_voters; j++) {
        if (strcmp(voters[j].name, voter_name) == 0) {
            break;
        }
    }

    if (j == num_voters) {
        printf("Error: Voter not found.\n");
        return;
    }

    if (voters[j].voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    candidates[i].votes++;
    voters[j].voted = 1;
}

void print_results() {
    int i;

    printf("Election Results:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int i;

    // Add candidates
    add_candidate("Ser Aemon Targaryen");
    add_candidate("Lord Tywin Lannister");
    add_candidate("Lady Margaery Tyrell");
    add_candidate("Lord Petyr Baelish");
    add_candidate("King Tommen Baratheon");

    // Add voters
    add_voter("Ser Gregor Clegane");
    add_voter("Ser Jaime Lannister");
    add_voter("Lady Brienne of Tarth");
    add_voter("Arya Stark");
    add_voter("Jon Snow");

    // Cast votes
    vote("Ser Gregor Clegane", "Ser Aemon Targaryen");
    vote("Ser Jaime Lannister", "Lord Tywin Lannister");
    vote("Lady Brienne of Tarth", "Lady Margaery Tyrell");
    vote("Arya Stark", "Lord Petyr Baelish");
    vote("Jon Snow", "King Tommen Baratheon");

    // Print results
    print_results();

    return 0;
}