//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

typedef struct {
    char name[50];
    int age;
    char gender;
} Voter;

typedef struct {
    char name[50];
    int votes;
} Candidate;

void generate_voters(Voter voters[]) {
    for (int i = 0; i < NUM_VOTERS; i++) {
        sprintf(voters[i].name, "Voter %d", i + 1);
        voters[i].age = rand() % 100;
        voters[i].gender = rand() % 2? 'M' : 'F';
    }
}

void generate_candidates(Candidate candidates[]) {
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        sprintf(candidates[i].name, "Candidate %d", i + 1);
        candidates[i].votes = 0;
    }
}

int main() {
    Voter voters[NUM_VOTERS];
    Candidate candidates[NUM_CANDIDATES];

    srand(time(NULL));
    generate_voters(voters);
    generate_candidates(candidates);

    int choice;
    char name[50];

    printf("Welcome to the Electronic Voting System!\n");
    printf("Please enter your name: ");
    scanf("%s", name);

    printf("Please enter your choice of candidate:\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    scanf("%d", &choice);

    candidates[choice - 1].votes++;

    printf("Thank you for voting, %s!\n", name);

    return 0;
}