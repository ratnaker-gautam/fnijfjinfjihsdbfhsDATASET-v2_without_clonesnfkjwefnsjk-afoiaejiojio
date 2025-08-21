//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int voter_id;
    int voted;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        return;
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(char* name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voter_id = num_voters + 1;
    voters[num_voters].voted = 0;
    num_voters++;
}

void vote(int voter_id, int candidate_id) {
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes == candidate_id) {
            for (int j = 0; j < num_voters; j++) {
                if (voters[j].voter_id == voter_id &&!voters[j].voted) {
                    voters[j].voted = 1;
                    candidates[i].votes++;
                    break;
                }
            }
            break;
        }
    }
}

void display_results() {
    printf("Election Results:\n");
    printf("================\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("John Smith");
    add_candidate("Jane Doe");
    add_voter("Alice Johnson");
    add_voter("Bob Brown");
    vote(1, 0);
    vote(2, 1);
    display_results();
    return 0;
}