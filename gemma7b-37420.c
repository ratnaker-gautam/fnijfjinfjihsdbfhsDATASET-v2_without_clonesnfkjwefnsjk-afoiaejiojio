//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the electronic voting system structure
typedef struct ElectronicVotingSystem {
    char candidate_names[10][20];
    int candidate_votes[10];
    int num_candidates;
} ElectronicVotingSystem;

ElectronicVotingSystem evs;

void initialize_evs() {
    evs.num_candidates = 0;
}

void add_candidate(char *name) {
    evs.num_candidates++;
    strcpy(evs.candidate_names[evs.num_candidates - 1], name);
    evs.candidate_votes[evs.num_candidates - 1] = 0;
}

void vote(char *candidate_name) {
    int i;
    for (i = 0; i < evs.num_candidates; i++) {
        if (strcmp(evs.candidate_names[i], candidate_name) == 0) {
            evs.candidate_votes[i]++;
            break;
        }
    }
}

void display_results() {
    int i;
    printf("Election Results:\n");
    for (i = 0; i < evs.num_candidates; i++) {
        printf("%s: %d votes\n", evs.candidate_names[i], evs.candidate_votes[i]);
    }
    printf("Winner: %s\n", evs.candidate_names[0]);
}

int main() {
    initialize_evs();
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Peter Pan");
    vote("John Doe");
    vote("Jane Doe");
    vote("Peter Pan");
    display_results();

    return 0;
}