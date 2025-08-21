//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate_t;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int voted;
    int choice;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

void add_candidate(char* name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            break;
        }
    }
}

void add_voter(char* name) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            voters[i].voted = 0;
            break;
        }
    }
}

void vote(char* voter_name, int candidate_index) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voters[i].voted = 1;
            voters[i].choice = candidate_index;
            break;
        }
    }
}

void print_results() {
    int i, j, max_votes = 0;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0]!= '\0') {
            printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
            if (candidates[i].votes > max_votes) {
                max_votes = candidates[i].votes;
            }
        }
    }
    printf("\nTotal votes: %d\n", max_votes);
}

int main() {
    int i, choice;
    char name[MAX_NAME_LENGTH];

    add_candidate("John Doe");
    add_candidate("Jane Doe");

    add_voter("Alice");
    add_voter("Bob");

    vote("Alice", 0);
    vote("Bob", 1);

    print_results();

    return 0;
}