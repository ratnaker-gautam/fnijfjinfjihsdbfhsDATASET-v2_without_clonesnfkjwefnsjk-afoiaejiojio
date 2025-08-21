//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int voter_id;
    int voted_candidate;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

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

void add_voter(char* name, int voter_id) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    strcpy(voters[num_voters].name, name);
    voters[num_voters].voter_id = voter_id;
    voters[num_voters].voted_candidate = -1;
    num_voters++;
}

void vote(int voter_id, int candidate_index) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (voters[i].voter_id == voter_id) {
            if (voters[i].voted_candidate!= -1) {
                printf("Error: Voter has already voted.\n");
                return;
            }
            voters[i].voted_candidate = candidate_index;
            candidates[candidate_index].votes++;
            break;
        }
    }
}

void print_results() {
    int i, max_votes = 0;
    for (i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
        }
    }
    printf("Election Results:\n");
    printf("--------------------\n");
    printf("Candidate\tVotes\n");
    printf("--------------------\n");
    for (i = 0; i < num_candidates; i++) {
        int bar_length = (int) (50.0 * candidates[i].votes / max_votes);
        printf("%-20s", candidates[i].name);
        printf("[");
        for (int j = 0; j < bar_length; j++) {
            printf("*");
        }
        for (int j = bar_length; j < 50; j++) {
            printf(" ");
        }
        printf("]\t%d\n", candidates[i].votes);
    }
}

int main() {
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");
    add_voter("Dave", 1);
    add_voter("Eve", 2);
    vote(1, 0);
    vote(2, 1);
    print_results();
    return 0;
}