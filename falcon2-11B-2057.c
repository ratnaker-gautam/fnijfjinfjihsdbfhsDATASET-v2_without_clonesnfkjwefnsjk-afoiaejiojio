//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTE_COUNT 100

typedef struct {
    char name[100];
    int votes;
} Candidate;

typedef struct {
    int id;
    char name[100];
    int votes;
} Voter;

typedef struct {
    int candidate_id;
    int votes;
} Vote;

int main() {
    srand(time(NULL));

    int num_candidates = MAX_CANDIDATES;
    int num_voters = MAX_VOTERS;
    int vote_count = MAX_VOTE_COUNT;

    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    Vote votes[MAX_VOTE_COUNT];

    for (int i = 0; i < num_candidates; i++) {
        strcpy(candidates[i].name, "Candidate ");
        candidates[i].votes = 0;
    }

    for (int i = 0; i < num_voters; i++) {
        strcpy(voters[i].name, "Voter ");
        voters[i].votes = 0;
    }

    for (int i = 0; i < vote_count; i++) {
        votes[i].candidate_id = -1;
        votes[i].votes = 0;
    }

    for (int i = 0; i < num_candidates; i++) {
        printf("Choose candidate %d: ", i + 1);
        scanf("%s", candidates[i].name);
        candidates[i].votes += 1;
    }

    for (int i = 0; i < num_voters; i++) {
        printf("Choose voter %d: ", i + 1);
        scanf("%s", voters[i].name);
        voters[i].votes += 1;
    }

    for (int i = 0; i < vote_count; i++) {
        printf("Choose vote %d: ", i + 1);
        scanf("%d", &votes[i].candidate_id);
        votes[i].votes += 1;
    }

    int max_votes = 0;
    int winner_id = -1;
    for (int i = 0; i < num_candidates; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_id = i;
        }
    }

    printf("Winner: Candidate %d\n", winner_id + 1);
    printf("Votes: %d\n", max_votes);

    return 0;
}