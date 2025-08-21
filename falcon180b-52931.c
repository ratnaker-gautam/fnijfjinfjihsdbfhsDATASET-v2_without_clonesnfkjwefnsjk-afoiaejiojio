//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int voter_id;
    int selected_candidate;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    if (num_candidates >= MAX_CANDIDATES) {
        printf("Error: too many candidates.\n");
        return;
    }

    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;

    num_candidates++;
}

void add_voter(char* name) {
    if (num_voters >= MAX_VOTERS) {
        printf("Error: too many voters.\n");
        return;
    }

    strcpy(voters[num_voters].name, name);
    voters[num_voters].voter_id = rand();
    voters[num_voters].selected_candidate = -1;

    num_voters++;
}

void start_election() {
    time_t start_time, end_time;

    printf("Election started.\n");
    time(&start_time);

    while (1) {
        time(&end_time);
        if (difftime(end_time, start_time) >= 86400) { // 24 hours
            break;
        }
    }

    printf("Election ended.\n");
    time(&end_time);
}

int main() {
    srand(time(NULL));

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    add_voter("John");
    add_voter("Jane");

    start_election();

    return 0;
}