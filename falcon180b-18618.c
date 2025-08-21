//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define VOTE_LENGTH 100

typedef struct {
    char name[VOTE_LENGTH];
    int age;
    int voter_id;
} Voter;

typedef struct {
    char name[VOTE_LENGTH];
    int vote_count;
} Candidate;

Voter voters[MAX_VOTERS];
Candidate candidates[MAX_CANDIDATES];

int num_voters = 0;
int num_candidates = 0;

void add_voter(char* name, int age, int voter_id) {
    strcpy(voters[num_voters].name, name);
    voters[num_voters].age = age;
    voters[num_voters].voter_id = voter_id;
    num_voters++;
}

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].vote_count = 0;
    num_candidates++;
}

void vote(int voter_id, int candidate_id) {
    for (int i = 0; i < num_voters; i++) {
        if (voters[i].voter_id == voter_id) {
            for (int j = 0; j < num_candidates; j++) {
                if (candidates[j].vote_count == candidate_id) {
                    candidates[j].vote_count++;
                    break;
                }
            }
            break;
        }
    }
}

void display_results() {
    printf("Candidate\t\tVote Count\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s\t\t%d\n", candidates[i].name, candidates[i].vote_count);
    }
}

int main() {
    add_voter("John Doe", 25, 1);
    add_voter("Jane Doe", 30, 2);
    add_candidate("Alice");
    add_candidate("Bob");
    vote(1, 0);
    vote(2, 0);
    vote(1, 1);
    display_results();
    return 0;
}