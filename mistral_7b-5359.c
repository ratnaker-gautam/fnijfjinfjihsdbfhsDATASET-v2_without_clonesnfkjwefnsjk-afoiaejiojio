//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 50

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[20];
    int voter_id;
    int candidate_id;
} vote_t;

candidate_t candidates[MAX_CANDIDATES];
vote_t votes_log[MAX_VOTERS];
int num_candidates = 0, num_voters = 0;

void register_candidate(char *name) {
    if (num_candidates < MAX_CANDIDATES) {
        strcpy(candidates[num_candidates].name, name);
        candidates[num_candidates].votes = 0;
        num_candidates++;
    }
}

int find_candidate_index(char *name) {
    for (int i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void register_vote(char *voter_name, int candidate_id) {
    if (num_voters < MAX_VOTERS) {
        strcpy(votes_log[num_voters].name, voter_name);
        votes_log[num_voters].candidate_id = candidate_id;
        num_voters++;

        candidates[candidate_id].votes++;
    }
}

void print_results() {
    printf("Results:\n");
    for (int i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));

    register_candidate("John Doe");
    register_candidate("Jane Doe");

    for (int i = 0; i < 50; i++) {
        char voter_name[50];
        int candidate_id;

        printf("Voter %d: ", i + 1);
        scanf("%s", voter_name);

        candidate_id = find_candidate_index(voter_name);

        if (candidate_id != -1) {
            register_vote(voter_name, candidate_id);
        } else {
            printf("Invalid voter. Please register before voting.\n");
            i--;
        }
    }

    print_results();

    return 0;
}