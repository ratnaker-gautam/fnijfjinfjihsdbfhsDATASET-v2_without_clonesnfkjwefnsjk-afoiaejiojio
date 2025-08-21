//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 5
#define MAX_VOTES 100

typedef struct Voter {
    char name[20];
    int vote_id;
    int vote_cast;
} Voter;

typedef struct Ballot {
    char candidate_name[20];
    int votes;
} Ballot;

Voter voters[MAX_VOTES];
Ballot ballots[MAX_CANDIDATES];

void initialize_voters() {
    for (int i = 0; i < MAX_VOTES; i++) {
        voters[i].vote_id = i;
        strcpy(voters[i].name, "");
        voters[i].vote_cast = 0;
    }
}

void initialize_ballots() {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        ballots[i].votes = 0;
        strcpy(ballots[i].candidate_name, "");
    }
}

void cast_vote(int voter_id, int candidate_id) {
    if (voters[voter_id].vote_cast) {
        printf("Error: You have already voted.");
        return;
    }

    voters[voter_id].vote_cast = 1;
    ballots[candidate_id].votes++;
}

void print_results() {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s has received %d votes.\n", ballots[i].candidate_name, ballots[i].votes);
    }
}

int main() {
    initialize_voters();
    initialize_ballots();

    // Simulate some votes
    cast_vote(0, 2);
    cast_vote(1, 1);
    cast_vote(2, 3);
    cast_vote(3, 2);

    print_results();

    return 0;
}