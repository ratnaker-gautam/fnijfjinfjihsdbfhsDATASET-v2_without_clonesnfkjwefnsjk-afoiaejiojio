//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 100
#define MAX_VOTERS 1000
#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int id;
} candidate;

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name, int id) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].id = id;
    num_candidates++;
}

void add_voter(char* name, int id) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].id = id;
    num_voters++;
}

void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s\n", i+1, candidates[i].name);
    }
}

void print_voters() {
    printf("Voters:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("%d. %s\n", i+1, voters[i].name);
    }
}

int main() {
    add_candidate("Alice", 1);
    add_candidate("Bob", 2);
    add_candidate("Charlie", 3);

    add_voter("Alice", 1);
    add_voter("Bob", 2);
    add_voter("Charlie", 3);

    print_candidates();
    print_voters();

    return 0;
}