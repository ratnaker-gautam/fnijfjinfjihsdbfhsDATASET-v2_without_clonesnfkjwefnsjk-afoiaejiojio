//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_NAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int status;
} Voter;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

Voter voters[MAX_VOTERS];
Candidate candidates[MAX_CANDIDATES];
int num_candidates = 0;
int num_voters = 0;

void init() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].status = 0;
    }
    num_candidates = 0;
    num_voters = 0;
}

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name, char* password) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (!strcmp(voters[i].name, name)) {
            printf("Error: Voter already exists.\n");
            return;
        }
    }
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[num_voters].name, name);
    strcpy(voters[num_voters].password, password);
    voters[num_voters].status = 0;
    num_voters++;
}

int authenticate_voter(char* name, char* password) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (!strcmp(voters[i].name, name)) {
            if (!strcmp(voters[i].password, password)) {
                return i;
            }
        }
    }
    return -1;
}

void cast_vote(int voter_id, int candidate_id) {
    if (voter_id < 0 || voter_id >= num_voters) {
        printf("Error: Invalid voter ID.\n");
        return;
    }
    if (candidate_id < 0 || candidate_id >= num_candidates) {
        printf("Error: Invalid candidate ID.\n");
        return;
    }
    if (voters[voter_id].status == 1) {
        printf("Error: Voter has already voted.\n");
        return;
    }
    voters[voter_id].status = 1;
    candidates[candidate_id].votes++;
}

void print_results() {
    int i;
    printf("Election Results:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    init();
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_voter("Alice", "password");
    add_voter("Bob", "secret");
    cast_vote(0, 0);
    cast_vote(1, 1);
    print_results();
    return 0;
}