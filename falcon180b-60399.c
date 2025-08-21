//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Alan Turing
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<time.h>

#define VOTE_COUNT 5
#define CANDIDATE_COUNT 4

typedef struct {
    char name[50];
    int vote_count;
} Candidate;

typedef struct {
    Candidate candidates[CANDIDATE_COUNT];
} Ballot;

void generate_candidates(Ballot *ballot) {
    srand(time(NULL));
    for (int i = 0; i < CANDIDATE_COUNT; i++) {
        strcpy(ballot->candidates[i].name, "Candidate ");
        int length = rand() % 10 + 1;
        for (int j = 0; j < length; j++) {
            char c = rand() % 26 + 'a';
            strcat(ballot->candidates[i].name, &c);
        }
        ballot->candidates[i].vote_count = 0;
    }
}

void display_ballot(Ballot *ballot) {
    printf("Ballot:\n");
    for (int i = 0; i < CANDIDATE_COUNT; i++) {
        printf("%d. %s\n", i+1, ballot->candidates[i].name);
    }
}

int main() {
    Ballot ballot;
    generate_candidates(&ballot);
    display_ballot(&ballot);

    int choice;
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice >= 1 && choice <= CANDIDATE_COUNT) {
        ballot.candidates[choice-1].vote_count++;
        printf("\nThank you for voting for %s!\n", ballot.candidates[choice-1].name);
    } else {
        printf("\nInvalid choice.\n");
    }

    return 0;
}