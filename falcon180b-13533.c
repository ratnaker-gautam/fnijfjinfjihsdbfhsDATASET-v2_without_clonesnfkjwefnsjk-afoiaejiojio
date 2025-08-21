//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int vote;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    candidates[num_candidates].name[0] = '\0';
    strcat(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name) {
    voters[num_voters].name[0] = '\0';
    strcat(voters[num_voters].name, name);
    voters[num_voters].vote = -1;
    num_voters++;
}

void vote(int voter_index, int candidate_index) {
    voters[voter_index].vote = candidate_index;
}

int count_votes() {
    int total_votes = 0;
    for (int i = 0; i < num_candidates; i++) {
        candidates[i].votes = 0;
    }
    for (int i = 0; i < num_voters; i++) {
        int vote_index = voters[i].vote;
        if (vote_index >= 0 && vote_index < num_candidates) {
            candidates[vote_index].votes++;
            total_votes++;
        }
    }
    return total_votes;
}

void print_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(0));

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");
    add_voter("David");
    add_voter("Eve");

    vote(0, 0);
    vote(1, 1);
    vote(2, 2);
    vote(3, 0);
    vote(4, 1);

    int total_votes = count_votes();
    printf("Total votes: %d\n", total_votes);

    print_results();

    return 0;
}