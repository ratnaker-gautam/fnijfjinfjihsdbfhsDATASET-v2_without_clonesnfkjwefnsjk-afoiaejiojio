//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int voted;
} Voter;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

Voter voters[MAX_VOTERS];
Candidate candidates[MAX_CANDIDATES];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name, char* password) {
    strcpy(voters[num_voters].name, name);
    strcpy(voters[num_voters].password, password);
    voters[num_voters].voted = 0;
    num_voters++;
}

void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int authenticate_voter(char* name, char* password) {
    for (int i = 0; i < num_voters; i++) {
        if (!strcmp(name, voters[i].name) &&!strcmp(password, voters[i].password)) {
            return i;
        }
    }
    return -1;
}

void vote(int voter_id, int candidate_id) {
    if (voter_id >= 0 && voter_id < num_voters &&!voters[voter_id].voted) {
        if (candidate_id >= 0 && candidate_id < num_candidates) {
            candidates[candidate_id].votes++;
            voters[voter_id].voted = 1;
        }
    }
}

void display_results() {
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s - %d votes\n", i + 1, candidates[i].name, candidates[i].votes);
    }
}

int main() {
    // Add candidates
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    // Add voters
    add_voter("alice", "password");
    add_voter("bob", "secret");
    add_voter("charlie", "12345");

    // Print candidates
    print_candidates();

    // Authenticate voters and cast votes
    int alice_id = authenticate_voter("alice", "password");
    if (alice_id >= 0) {
        vote(alice_id, 0);
    }

    int bob_id = authenticate_voter("bob", "secret");
    if (bob_id >= 0) {
        vote(bob_id, 1);
    }

    int charlie_id = authenticate_voter("charlie", "12345");
    if (charlie_id >= 0) {
        vote(charlie_id, 2);
    }

    // Display results
    display_results();

    return 0;
}