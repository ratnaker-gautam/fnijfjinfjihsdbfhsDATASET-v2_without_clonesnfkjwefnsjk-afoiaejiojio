//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int voter_id;
    int votes[MAX_CANDIDATES];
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
    for(int i=0; i<MAX_CANDIDATES; i++) {
        voters[num_voters].votes[i] = 0;
    }
    num_voters++;
}

void vote(int voter_id, int candidate_id) {
    int found = false;
    for(int i=0; i<num_voters; i++) {
        if(voters[i].voter_id == voter_id) {
            found = true;
            voters[i].votes[candidate_id]++;
            break;
        }
    }
    if(!found) {
        printf("Invalid voter ID: %d\n", voter_id);
    }
}

void display_results() {
    printf("\nElection Results:\n");
    int max_votes = 0;
    for(int i=0; i<num_candidates; i++) {
        if(candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
        }
    }
    for(int i=0; i<num_candidates; i++) {
        printf("%-20s %-10d (%d%%)\n", candidates[i].name, candidates[i].votes, (int)((double)candidates[i].votes/max_votes*100));
    }
}

int main() {
    add_candidate("John Smith");
    add_candidate("Jane Doe");
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Charlie");
    vote(1, 0);
    vote(2, 0);
    vote(3, 1);
    display_results();
    return 0;
}