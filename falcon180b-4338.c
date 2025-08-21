//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate_t;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int vote;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name)
{
    strncpy(candidates[num_candidates].name, name, MAX_NAME_LENGTH);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name)
{
    strncpy(voters[num_voters].name, name, MAX_NAME_LENGTH);
    voters[num_voters].vote = -1;
    num_voters++;
}

int get_candidate_index(char* name)
{
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int get_voter_index(char* name)
{
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void vote(int voter_index, int candidate_index)
{
    if (voters[voter_index].vote == -1) {
        voters[voter_index].vote = candidate_index;
        candidates[candidate_index].votes++;
    }
}

void print_results()
{
    printf("Election Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main()
{
    add_candidate("John Smith");
    add_candidate("Jane Doe");
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");

    vote(0, 0);
    vote(1, 1);
    vote(2, 0);

    print_results();

    return 0;
}