//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10

struct voter {
    char name[50];
    int vote;
};

struct candidate {
    char name[50];
    int vote_count;
};

struct election {
    struct voter voters[MAX_VOTERS];
    struct candidate candidates[MAX_CANDIDATES];
    int num_voters;
    int num_candidates;
    int current_voter;
    int current_candidate;
};

void init_election(struct election *e) {
    e->num_voters = 0;
    e->num_candidates = 0;
    e->current_voter = 0;
    e->current_candidate = 0;
}

void add_voter(struct election *e, char *name) {
    strcpy(e->voters[e->num_voters].name, name);
    e->voters[e->num_voters].vote = -1;
    e->num_voters++;
}

void add_candidate(struct election *e, char *name) {
    strcpy(e->candidates[e->num_candidates].name, name);
    e->candidates[e->num_candidates].vote_count = 0;
    e->num_candidates++;
}

void vote(struct election *e, int voter, int candidate) {
    e->voters[voter].vote = candidate;
    e->candidates[candidate].vote_count++;
}

int get_winner(struct election *e) {
    int winner = -1;
    int max_votes = -1;
    for (int i = 0; i < e->num_candidates; i++) {
        if (e->candidates[i].vote_count > max_votes) {
            max_votes = e->candidates[i].vote_count;
            winner = i;
        }
    }
    return winner;
}

int main() {
    struct election e;
    init_election(&e);

    add_voter(&e, "Alice");
    add_voter(&e, "Bob");
    add_voter(&e, "Charlie");
    add_voter(&e, "David");
    add_voter(&e, "Eve");

    add_candidate(&e, "Alice");
    add_candidate(&e, "Bob");
    add_candidate(&e, "Charlie");
    add_candidate(&e, "David");
    add_candidate(&e, "Eve");

    vote(&e, 0, 0);
    vote(&e, 1, 1);
    vote(&e, 2, 2);
    vote(&e, 3, 3);
    vote(&e, 4, 4);

    int winner = get_winner(&e);
    printf("The winner is %s\n", e.candidates[winner].name);

    return 0;
}