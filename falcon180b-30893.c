//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTE_LENGTH 100

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int vote_count;
} candidate;

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int vote_count;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].vote_count = 0;
    num_candidates++;
}

void add_voter(char* name) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].vote_count = 0;
    num_voters++;
}

void cast_vote(char* voter_name, char* candidate_name) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            int j;
            for (j = 0; j < num_candidates; j++) {
                if (strcmp(candidates[j].name, candidate_name) == 0) {
                    candidates[j].vote_count++;
                    voters[i].vote_count++;
                    break;
                }
            }
            break;
        }
    }
}

void print_results() {
    int i;
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].vote_count);
    }
}

int main() {
    add_candidate("John");
    add_candidate("Jane");
    add_candidate("Bob");

    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");

    cast_vote("Alice", "John");
    cast_vote("Alice", "Jane");
    cast_vote("Bob", "John");
    cast_vote("Charlie", "Bob");

    print_results();

    return 0;
}