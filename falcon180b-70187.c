//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int voter_id;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voter_id = num_voters + 1;
    num_voters++;
}

int get_candidate_index(char* name) {
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int get_voter_index(char* name) {
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void vote(char* voter_name, int candidate_index) {
    int voter_id = get_voter_index(voter_name);
    if (voter_id == -1) {
        printf("Voter not found.\n");
        return;
    }
    int candidate_id = candidate_index + 1;
    candidates[candidate_index].votes++;
    printf("Voter %s voted for candidate %s.\n", voter_name, candidates[candidate_index].name);
}

void show_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");
    add_voter("John");
    add_voter("Jane");
    add_voter("Jim");

    vote("John", 0);
    vote("Jane", 1);
    vote("Jim", 2);

    show_results();

    return 0;
}