//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct candidate {
    char name[50];
    int votes;
};

struct election {
    struct candidate candidates[10];
    int num_candidates;
    int total_votes;
};

void add_candidate(struct election *election, char *name) {
    strcpy(election->candidates[election->num_candidates].name, name);
    election->candidates[election->num_candidates].votes = 0;
    election->num_candidates++;
}

void vote(struct election *election, char *name) {
    for (int i = 0; i < election->num_candidates; i++) {
        if (strcmp(election->candidates[i].name, name) == 0) {
            election->candidates[i].votes++;
            election->total_votes++;
            return;
        }
    }

    printf("Invalid candidate name: %s\n", name);
}

void print_results(struct election *election) {
    printf("Election results:\n");
    for (int i = 0; i < election->num_candidates; i++) {
        printf("%s: %d votes (%.2f%%)\n", election->candidates[i].name, election->candidates[i].votes, (float)election->candidates[i].votes / election->total_votes * 100);
    }
}

int main() {
    struct election election;
    election.num_candidates = 0;
    election.total_votes = 0;

    add_candidate(&election, "John Doe");
    add_candidate(&election, "Jane Doe");
    add_candidate(&election, "Bob Smith");

    vote(&election, "John Doe");
    vote(&election, "Jane Doe");
    vote(&election, "Bob Smith");
    vote(&election, "John Doe");

    print_results(&election);

    return 0;
}