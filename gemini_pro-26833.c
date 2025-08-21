//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct candidate {
    char name[50];
    int votes;
};

struct voter {
    int id;
    int voted;
};

struct election {
    struct candidate candidates[10];
    int num_candidates;
    struct voter voters[100];
    int num_voters;
};

void add_candidate(struct election *e, char *name) {
    strcpy(e->candidates[e->num_candidates].name, name);
    e->candidates[e->num_candidates].votes = 0;
    e->num_candidates++;
}

void add_voter(struct election *e, int id) {
    e->voters[e->num_voters].id = id;
    e->voters[e->num_voters].voted = 0;
    e->num_voters++;
}

void vote(struct election *e, int id, int candidate_index) {
    if (e->voters[id].voted == 0) {
        e->candidates[candidate_index].votes++;
        e->voters[id].voted = 1;
    }
}

void print_results(struct election *e) {
    for (int i = 0; i < e->num_candidates; i++) {
        printf("%s: %d votes\n", e->candidates[i].name, e->candidates[i].votes);
    }
}

int main() {
    struct election e;

    e.num_candidates = 0;
    e.num_voters = 0;

    add_candidate(&e, "Alice");
    add_candidate(&e, "Bob");
    add_candidate(&e, "Charlie");

    add_voter(&e, 1);
    add_voter(&e, 2);
    add_voter(&e, 3);

    srand(time(NULL));

    for (int i = 0; i < e.num_voters; i++) {
        vote(&e, i, rand() % e.num_candidates);
    }

    print_results(&e);

    return 0;
}