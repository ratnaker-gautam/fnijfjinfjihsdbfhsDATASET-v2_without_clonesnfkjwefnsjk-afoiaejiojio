//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[32];
    int votes;
} candidate_t;

typedef struct {
    char name[32];
    int voted;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];
int num_candidates;
int num_voters;

void init_system() {
    num_candidates = 0;
    num_voters = 0;
}

void add_candidate(char *name) {
    if (num_candidates < MAX_CANDIDATES) {
        strcpy(candidates[num_candidates].name, name);
        candidates[num_candidates].votes = 0;
        num_candidates++;
    }
}

void add_voter(char *name) {
    if (num_voters < MAX_VOTERS) {
        strcpy(voters[num_voters].name, name);
        voters[num_voters].voted = 0;
        num_voters++;
    }
}

void vote(char *voter_name, char *candidate_name) {
    int i, j;

    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            if (!voters[i].voted) {
                for (j = 0; j < num_candidates; j++) {
                    if (strcmp(candidates[j].name, candidate_name) == 0) {
                        candidates[j].votes++;
                        voters[i].voted = 1;
                        break;
                    }
                }
            }
            break;
        }
    }
}

void print_results() {
    int i;

    printf("Election Results:\n");

    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    init_system();

    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Bob Smith");

    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    vote("Alice", "John Doe");
    vote("Bob", "Jane Doe");
    vote("Carol", "Bob Smith");

    print_results();

    return 0;
}