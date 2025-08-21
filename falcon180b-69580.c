//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} voter;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int vote_count;
} candidate;

voter voters[MAX_VOTERS];
candidate candidates[MAX_CANDIDATES];
int num_candidates = 0;
int num_voters = 0;

void init_election() {
    memset(voters, 0, sizeof(voters));
    memset(candidates, 0, sizeof(candidates));
    num_candidates = 0;
    num_voters = 0;
}

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }

    strncpy(candidates[num_candidates].name, name, MAX_NAME_LENGTH);
    candidates[num_candidates].vote_count = 0;
    num_candidates++;
}

void add_voter(char* name, char* password) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }

    strncpy(voters[num_voters].name, name, MAX_NAME_LENGTH);
    strncpy(voters[num_voters].password, password, MAX_PASSWORD_LENGTH);
    num_voters++;
}

int authenticate_voter(char* name, char* password) {
    int i;

    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0 && strcmp(voters[i].password, password) == 0) {
            return i;
        }
    }

    return -1;
}

void vote(int voter_id, int candidate_id) {
    if (voter_id < 0 || voter_id >= num_voters || candidate_id < 0 || candidate_id >= num_candidates) {
        printf("Error: Invalid input.\n");
        return;
    }

    candidates[candidate_id].vote_count++;
}

void print_results() {
    int i;

    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].vote_count);
    }
}

int main() {
    init_election();

    add_candidate("John Doe");
    add_candidate("Jane Smith");

    add_voter("Alice", "password");
    add_voter("Bob", "secret");

    int voter_id = authenticate_voter("Alice", "password");
    if (voter_id >= 0) {
        vote(voter_id, 0);
    }

    voter_id = authenticate_voter("Bob", "secret");
    if (voter_id >= 0) {
        vote(voter_id, 1);
    }

    print_results();

    return 0;
}