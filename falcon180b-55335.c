//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_VOTERS 1000
#define MAX_CANDIDATES 10
#define MAX_VOTES 1000

typedef struct {
    char name[50];
    int age;
} voter;

typedef struct {
    char name[50];
    int votes;
} candidate;

voter voters[MAX_VOTERS];
candidate candidates[MAX_CANDIDATES];
int num_voters, num_candidates;

void init() {
    num_voters = 0;
    num_candidates = 0;
}

void add_voter(char* name, int age) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: cannot add more voters.\n");
        return;
    }
    strcpy(voters[num_voters].name, name);
    voters[num_voters].age = age;
    num_voters++;
}

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: cannot add more candidates.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void vote(char* voter_name, int candidate_index) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            candidates[candidate_index].votes++;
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
    init();
    add_voter("Alice", 25);
    add_voter("Bob", 30);
    add_candidate("Charlie");
    add_candidate("David");
    vote("Alice", 0);
    vote("Bob", 0);
    vote("Alice", 1);
    print_results();
    return 0;
}