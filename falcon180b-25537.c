//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

struct candidate {
    char name[50];
    int votes;
};

struct voter {
    char name[50];
    int age;
    int choice;
};

void print_candidates(struct candidate candidates[NUM_CANDIDATES]) {
    printf("Candidate Name\tVotes\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s\t\t%d\n", candidates[i].name, candidates[i].votes);
    }
}

void print_voters(struct voter voters[NUM_VOTERS]) {
    printf("Voter Name\tAge\t\tChoice\n");
    for (int i = 0; i < NUM_VOTERS; i++) {
        printf("%s\t%d\t\t%d\n", voters[i].name, voters[i].age, voters[i].choice);
    }
}

int main() {
    struct candidate candidates[NUM_CANDIDATES];
    struct voter voters[NUM_VOTERS];

    // Initialize candidate names and votes
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        sprintf(candidates[i].name, "Candidate %d", i+1);
        candidates[i].votes = 0;
    }

    // Initialize voter names, ages, and choices
    for (int i = 0; i < NUM_VOTERS; i++) {
        sprintf(voters[i].name, "Voter %d", i+1);
        voters[i].age = rand() % 100;
        voters[i].choice = rand() % NUM_CANDIDATES;
    }

    // Conduct the election
    for (int i = 0; i < NUM_VOTERS; i++) {
        candidates[voters[i].choice - 1].votes++;
    }

    // Print the results
    printf("\nElection Results:\n");
    print_candidates(candidates);
    printf("\n");
    print_voters(voters);

    return 0;
}