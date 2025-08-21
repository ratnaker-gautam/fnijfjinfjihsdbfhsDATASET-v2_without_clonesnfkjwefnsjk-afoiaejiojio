//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 10
#define MAX_VOTE_OPTIONS 3

typedef struct {
    int id;
    char name[50];
    int votes[MAX_CANDIDATES];
} Voter;

typedef struct {
    int id;
    char name[50];
    int vote_count;
} Candidate;

typedef struct {
    int voter_id;
    int candidate_id;
} Vote;

void generate_voters(Voter* voters, int num_voters) {
    for (int i = 0; i < num_voters; i++) {
        voters[i].id = i;
        strcpy(voters[i].name, "Voter");
        for (int j = 0; j < MAX_CANDIDATES; j++) {
            voters[i].votes[j] = 0;
        }
    }
}

void generate_candidates(Candidate* candidates, int num_candidates) {
    for (int i = 0; i < num_candidates; i++) {
        candidates[i].id = i;
        strcpy(candidates[i].name, "Candidate");
        candidates[i].vote_count = 0;
    }
}

void print_voters(Voter* voters, int num_voters) {
    printf("Voters:\n");
    for (int i = 0; i < num_voters; i++) {
        printf("%d: %s\n", voters[i].id, voters[i].name);
    }
}

void print_candidates(Candidate* candidates, int num_candidates) {
    printf("Candidates:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%d: %s (%d votes)\n", candidates[i].id, candidates[i].name, candidates[i].vote_count);
    }
}

void vote(Voter* voters, int num_voters, Candidate* candidates, int num_candidates, int voter_id, int candidate_id) {
    if (voter_id >= 0 && voter_id < num_voters && candidate_id >= 0 && candidate_id < num_candidates) {
        voters[voter_id].votes[candidate_id]++;
        candidates[candidate_id].vote_count++;
    }
}

int main() {
    srand(time(NULL));

    Voter voters[MAX_VOTERS];
    generate_voters(voters, MAX_VOTERS);

    Candidate candidates[MAX_CANDIDATES];
    generate_candidates(candidates, MAX_CANDIDATES);

    print_voters(voters, MAX_VOTERS);
    print_candidates(candidates, MAX_CANDIDATES);

    int num_votes = 100;
    for (int i = 0; i < num_votes; i++) {
        int voter_id = rand() % MAX_VOTERS;
        int candidate_id = rand() % MAX_CANDIDATES;
        vote(voters, MAX_VOTERS, candidates, MAX_CANDIDATES, voter_id, candidate_id);
    }

    print_voters(voters, MAX_VOTERS);
    print_candidates(candidates, MAX_CANDIDATES);

    return 0;
}