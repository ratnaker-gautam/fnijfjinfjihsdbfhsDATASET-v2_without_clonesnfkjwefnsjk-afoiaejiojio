//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate_t;

candidate_t candidates[MAX_CANDIDATES];

void add_candidate(char* name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES && candidates[i].name[0]!= '\0'; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return;
        }
    }
    strcpy(candidates[i].name, name);
    candidates[i].votes = 0;
}

void vote(int voter_id, char* candidate_name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES && candidates[i].name[0]!= '\0'; i++) {
        if (strcmp(candidates[i].name, candidate_name) == 0) {
            candidates[i].votes++;
            break;
        }
    }
}

void print_results() {
    int i;
    printf("Election Results:\n");
    for (i = 0; i < MAX_CANDIDATES && candidates[i].name[0]!= '\0'; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int i, j;
    char name[50];
    srand(time(NULL));
    for (i = 0; i < MAX_CANDIDATES; i++) {
        sprintf(name, "Candidate %d", i + 1);
        add_candidate(name);
    }
    for (i = 0; i < MAX_VOTERS; i++) {
        sprintf(name, "Voter %d", i + 1);
        vote(i, name);
    }
    print_results();
    return 0;
}