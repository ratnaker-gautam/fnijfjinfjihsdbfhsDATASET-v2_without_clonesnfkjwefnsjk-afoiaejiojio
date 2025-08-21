//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate_t;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int voter_id;
    int choice;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

void initialize_candidates() {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void initialize_voters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].voter_id = i + 1;
        voters[i].choice = -1;
    }
}

void add_candidate(char* name) {
    int candidate_index = 0;
    while (candidate_index < MAX_CANDIDATES && candidates[candidate_index].name[0]!= '\0') {
        candidate_index++;
    }
    strcpy(candidates[candidate_index].name, name);
}

void vote(int voter_id, int candidate_id) {
    int choice_index = 0;
    while (choice_index < MAX_CANDIDATES && voters[voter_id - 1].choice!= candidate_id) {
        choice_index++;
    }
    if (choice_index == MAX_CANDIDATES) {
        printf("Invalid candidate choice.\n");
        return;
    }
    voters[voter_id - 1].choice = candidate_id;
    candidates[candidate_id - 1].votes++;
}

void display_results() {
    printf("Election Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > 0) {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    initialize_candidates();
    initialize_voters();

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    vote(1, 1);
    vote(2, 2);
    vote(3, 1);
    vote(4, 3);

    display_results();

    return 0;
}