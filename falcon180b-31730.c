//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 10
#define MAX_VOTER_ID 999

typedef struct {
    int id;
    int vote;
} Voter;

typedef struct {
    char name[20];
    int votes;
} Candidate;

Candidate candidates[NUM_CANDIDATES] = {
    {"Alice", 0},
    {"Bob", 0},
    {"Charlie", 0},
    {"David", 0},
    {"Eve", 0}
};

Voter voters[NUM_VOTERS] = {
    {1, 0},
    {2, 0},
    {3, 0},
    {4, 0},
    {5, 0},
    {6, 0},
    {7, 0},
    {8, 0},
    {9, 0},
    {10, 0}
};

int total_votes = 0;

void *vote(void *param) {
    int id = *(int *)param;
    int candidate_id = -1;
    int i;

    printf("Voter %d is voting...\n", id);
    for (i = 0; i < NUM_CANDIDATES; i++) {
        printf("Candidate %d: %s\n", i, candidates[i].name);
    }

    printf("Enter the ID of the candidate you want to vote for: ");
    scanf("%d", &candidate_id);

    if (candidate_id >= 0 && candidate_id < NUM_CANDIDATES) {
        candidates[candidate_id].votes++;
        voters[id].vote = candidate_id;
        total_votes++;
        printf("Thank you for voting!\n");
    } else {
        printf("Invalid candidate ID.\n");
    }

    pthread_exit(0);
}

void print_results() {
    int i;

    printf("\nElection results:\n");
    for (i = 0; i < NUM_CANDIDATES; i++) {
        printf("Candidate %d: %s - %d votes\n", i, candidates[i].name, candidates[i].votes);
    }

    printf("\nTotal votes: %d\n", total_votes);
}

int main() {
    int i;
    pthread_t threads[NUM_VOTERS];

    srand(time(NULL));
    for (i = 0; i < NUM_VOTERS; i++) {
        voters[i].id = i + 1;
    }

    for (i = 0; i < NUM_VOTERS; i++) {
        pthread_create(&threads[i], NULL, vote, &voters[i].id);
    }

    for (i = 0; i < NUM_VOTERS; i++) {
        pthread_join(threads[i], NULL);
    }

    print_results();

    return 0;
}