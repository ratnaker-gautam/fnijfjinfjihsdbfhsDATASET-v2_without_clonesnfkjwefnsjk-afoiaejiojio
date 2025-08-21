//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    char name[50];
    int vote;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

void init_candidates() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void init_voters() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].vote = -1;
    }
}

void add_candidate(char *name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes == 0) {
            strcpy(candidates[i].name, name);
            break;
        }
    }
}

int get_candidate_index(char *name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_vote(char *name) {
    int index = get_candidate_index(name);
    if (index!= -1) {
        candidates[index].votes++;
    }
}

void vote(char *name) {
    int index = get_candidate_index(name);
    if (index!= -1) {
        int i;
        for (i = 0; i < MAX_VOTERS; i++) {
            if (voters[i].vote == -1) {
                voters[i].vote = index;
                break;
            }
        }
    }
}

void print_results() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > 0) {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
        }
    }
}

int main() {
    init_candidates();
    init_voters();

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");

    vote("Alice");
    vote("Bob");
    vote("Charlie");

    print_results();

    return 0;
}