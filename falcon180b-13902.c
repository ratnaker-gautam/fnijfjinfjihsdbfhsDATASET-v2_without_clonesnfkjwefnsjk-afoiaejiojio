//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTE_OPTIONS 10

typedef struct {
    char name[50];
    int votes;
} candidate;

typedef struct {
    int voter_id;
    int vote_option;
} vote;

candidate candidates[MAX_CANDIDATES];
vote votes[MAX_VOTERS][MAX_VOTE_OPTIONS];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: Maximum number of candidates reached.\n");
        exit(1);
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void add_voter(int voter_id) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        exit(1);
    }
    for (int i = 0; i < MAX_VOTE_OPTIONS; i++) {
        votes[num_voters][i].voter_id = voter_id;
        votes[num_voters][i].vote_option = -1;
    }
    num_voters++;
}

void cast_vote(int voter_id, int vote_option) {
    for (int i = 0; i < num_voters; i++) {
        if (votes[i][0].voter_id == voter_id) {
            for (int j = 0; j < MAX_VOTE_OPTIONS; j++) {
                if (votes[i][j].vote_option == -1) {
                    votes[i][j].vote_option = vote_option;
                    break;
                }
            }
            break;
        }
    }
}

void print_results() {
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter(1);
    cast_vote(1, 0); // voter 1 votes for Alice

    add_voter(2);
    cast_vote(2, 1); // voter 2 votes for Bob

    add_voter(3);
    cast_vote(3, 2); // voter 3 votes for Charlie

    print_results();

    return 0;
}