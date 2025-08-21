//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTER_NAME_LENGTH 50
#define MAX_CANDIDATE_NAME_LENGTH 50
#define MAX_CANDIDATE_DESCRIPTION_LENGTH 200

typedef struct {
    char name[MAX_CANDIDATE_NAME_LENGTH];
    char description[MAX_CANDIDATE_DESCRIPTION_LENGTH];
} Candidate;

typedef struct {
    char name[MAX_VOTER_NAME_LENGTH];
    int voter_id;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name, char* description) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    strcpy(candidates[num_candidates].description, description);
    num_candidates++;
}

void add_voter(char* name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voter_id = num_voters + 1;
    num_voters++;
}

void print_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d. %s - %s\n", i + 1, candidates[i].name, candidates[i].description);
    }
}

void print_voters() {
    printf("Voters:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("%d. %s\n", i + 1, voters[i].name);
    }
}

int main() {
    srand(time(NULL));
    add_candidate("Candidate 1", "This is candidate 1's description.");
    add_candidate("Candidate 2", "This is candidate 2's description.");
    add_candidate("Candidate 3", "This is candidate 3's description.");
    add_voter("Voter 1");
    add_voter("Voter 2");
    add_voter("Voter 3");
    print_candidates();
    print_voters();
    return 0;
}