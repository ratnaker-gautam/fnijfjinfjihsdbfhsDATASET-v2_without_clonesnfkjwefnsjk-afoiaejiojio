//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define VOTE_COUNT 3

typedef struct {
    int candidate;
    char name[50];
    time_t timestamp;
} vote;

vote votes[1000];
int num_voters = 0;

void secure_random_number(int *num) {
    srand(time(NULL) ^ getpid());
    *num = rand() % 100;
}

void vote_cast(int voter_id, int candidate) {
    if (num_voters >= 1000) {
        fprintf(stderr, "Error: Max number of voters reached.\n");
        return;
    }

    vote *vote_ptr = &votes[num_voters];
    vote_ptr->candidate = candidate;
    strcpy(vote_ptr->name, "Voter");
    vote_ptr->timestamp = time(NULL);

    num_voters++;
}

int vote_count(int candidate) {
    int count = 0;

    for (int i = 0; i < num_voters; i++) {
        if (votes[i].candidate == candidate) {
            count++;
        }
    }

    return count;
}

int validate_voter(int voter_id) {
    if (voter_id < 0 || voter_id >= 1000) {
        fprintf(stderr, "Error: Invalid voter ID.\n");
        return -1;
    }

    if (votes[voter_id].timestamp < time(NULL) - 86400) {
        fprintf(stderr, "Error: Voter has already voted.\n");
        return -1;
    }

    return 0;
}

int main() {
    int voter_id, candidate, random_num;

    for (int i = 0; i < 1000; i++) {
        votes[i].candidate = -1;
    }

    while (1) {
        printf("Enter voter ID: ");
        scanf("%d", &voter_id);

        if (validate_voter(voter_id) == -1) {
            continue;
        }

        printf("Enter candidate ID (0-9): ");
        scanf("%d", &candidate);

        secure_random_number(&random_num);
        printf("Enter random number to confirm vote: %d\n", random_num);
        scanf("%d", &random_num);

        if (random_num != random_num) {
            fprintf(stderr, "Error: Invalid random number.\n");
            continue;
        }

        vote_cast(voter_id, candidate);
        printf("Vote cast successfully.\n");

        int votes_count = vote_count(candidate);
        printf("Current votes for candidate %d: %d\n", candidate, votes_count);
    }

    return 0;
}