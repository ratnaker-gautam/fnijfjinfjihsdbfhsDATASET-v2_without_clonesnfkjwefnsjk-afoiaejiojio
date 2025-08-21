//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

struct candidate {
    char name[50];
    int votes;
};

struct voter {
    int id;
    int has_voted;
};

struct election {
    struct candidate candidates[MAX_CANDIDATES];
    struct voter voters[MAX_VOTERS];
    int num_candidates;
    int num_voters;
};

void init_election(struct election *election) {
    election->num_candidates = 0;
    election->num_voters = 0;

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        election->candidates[i].votes = 0;
    }

    for (int i = 0; i < MAX_VOTERS; i++) {
        election->voters[i].has_voted = 0;
    }
}

void add_candidate(struct election *election, char *name) {
    if (election->num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strcpy(election->candidates[election->num_candidates].name, name);
    election->num_candidates++;
}

void add_voter(struct election *election, int id) {
    if (election->num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    election->voters[election->num_voters].id = id;
    election->num_voters++;
}

void vote(struct election *election, int voter_id, int candidate_id) {
    if (voter_id < 0 || voter_id >= election->num_voters) {
        printf("Error: Invalid voter ID.\n");
        return;
    }

    if (candidate_id < 0 || candidate_id >= election->num_candidates) {
        printf("Error: Invalid candidate ID.\n");
        return;
    }

    if (election->voters[voter_id].has_voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }

    election->candidates[candidate_id].votes++;
    election->voters[voter_id].has_voted = 1;
}

void print_results(struct election *election) {
    printf("Election Results:\n");

    for (int i = 0; i < election->num_candidates; i++) {
        printf("%s: %d votes\n", election->candidates[i].name, election->candidates[i].votes);
    }
}

int main() {
    struct election election;

    init_election(&election);

    add_candidate(&election, "John Doe");
    add_candidate(&election, "Jane Smith");

    add_voter(&election, 1);
    add_voter(&election, 2);

    vote(&election, 1, 0);
    vote(&election, 2, 1);

    print_results(&election);

    return 0;
}