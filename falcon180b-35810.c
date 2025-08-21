//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_VOTES_PER_VOTER 1

typedef struct {
    char name[30];
    char party[30];
} candidate;

typedef struct {
    char name[30];
    int vote;
} voter;

candidate candidates[MAX_CANDIDATES];
voter voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name, char* party) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Maximum number of candidates reached.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    strcpy(candidates[num_candidates].party, party);

    num_candidates++;
}

void add_voter(char* name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Maximum number of voters reached.\n");
        return;
    }

    strcpy(voters[num_voters].name, name);

    num_voters++;
}

void cast_vote(char* voter_name, int candidate_index) {
    for (int i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voters[i].vote = candidate_index;
            return;
        }
    }

    printf("Voter not found.\n");
}

void display_results() {
    int total_votes = 0;
    int votes_per_candidate[MAX_CANDIDATES] = {0};

    for (int i = 0; i < num_voters; i++) {
        total_votes++;
        votes_per_candidate[voters[i].vote]++;
    }

    printf("Election results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s (%s) - %d votes (%d%%)\n", candidates[i].name, candidates[i].party, votes_per_candidate[i], (int)((float)votes_per_candidate[i] / total_votes * 100.0));
    }
}

int main() {
    srand(time(NULL));

    add_candidate("John Doe", "Democrat");
    add_candidate("Jane Smith", "Republican");

    add_voter("Alice Johnson");
    add_voter("Bob Brown");

    cast_vote("Alice Johnson", 0);
    cast_vote("Bob Brown", 1);

    display_results();

    return 0;
}