//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[100];
    int votes;
} candidate_t;

typedef struct {
    char name[100];
    int voter_id;
    int voted_candidate;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name, int voter_id) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voter_id = voter_id;
    num_voters++;
}

void vote(int voter_id, int voted_candidate) {
    for (int i = 0; i < num_voters; i++) {
        if (voters[i].voter_id == voter_id) {
            voters[i].voted_candidate = voted_candidate;
            candidates[voted_candidate - 1].votes++;
            break;
        }
    }
}

void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter("John", 1);
    add_voter("Jane", 2);
    add_voter("Jim", 3);

    vote(1, 1);
    vote(2, 2);
    vote(3, 1);

    print_results();

    return 0;
}