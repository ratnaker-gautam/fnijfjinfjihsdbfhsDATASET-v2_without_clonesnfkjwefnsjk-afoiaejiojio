//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    char id[20];
} voter;

typedef struct {
    char name[50];
    int vote_count;
} candidate;

voter voters[MAX_VOTERS];
candidate candidates[MAX_CANDIDATES];
int num_voters = 0;
int num_candidates = 0;

void add_voter(char *name, char *id) {
    strcpy(voters[num_voters].name, name);
    strcpy(voters[num_voters].id, id);
    num_voters++;
}

void add_candidate(char *name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].vote_count = 0;
    num_candidates++;
}

int authenticate_voter(char *id) {
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

void vote(int voter_id, int candidate_id) {
    int voter_index = authenticate_voter(voters[voter_id].id);
    if (voter_index!= -1) {
        candidates[candidate_id].vote_count++;
    }
}

void display_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].vote_count);
    }
}

int main() {
    add_voter("John Doe", "V001");
    add_voter("Jane Doe", "V002");
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    vote(0, 0);
    vote(1, 1);
    vote(0, 2);

    display_results();

    return 0;
}