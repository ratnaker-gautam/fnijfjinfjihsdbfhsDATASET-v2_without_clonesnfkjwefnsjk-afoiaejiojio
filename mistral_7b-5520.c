//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    int age;
    char gender;
} Voter;

typedef struct {
    char candidate[50];
    int votes;
} Candidate;

void register_voter(Voter voters[], int size);
void vote(Candidate candidates[], Voter voter, int size);
void display_results(Candidate candidates[], int size);

int main() {
    srand(time(NULL));
    int size = 10;
    Voter voters[size];
    Candidate candidates[3];

    strcpy(candidates[0].candidate, "True Love");
    strcpy(candidates[1].candidate, "Eternal Bliss");
    strcpy(candidates[2].candidate, "Passionate Dreams");

    register_voters(voters, size);

    for (int i = 0; i < size; i++) {
        printf("\nDear %s,", voters[i].name);
        vote(candidates, voters[i], size);
    }

    printf("\n\nResults:\n");
    display_results(candidates, size);

    return 0;
}

void register_voters(Voter voters[], int size) {
    for (int i = 0; i < size; i++) {
        printf("\nEnter voter name: ");
        scanf("%s", voters[i].name);
        printf("Enter voter age: ");
        scanf("%d", &voters[i].age);
        printf("Enter voter gender (M/F): ");
        scanf(" %c", &voters[i].gender);
    }
}

void vote(Candidate candidates[], Voter voter, int size) {
    int choice = rand() % 3;

    printf("\nDear %s, you will vote for %s.\n", voter.name, candidates[choice].candidate);
    candidates[choice].votes++;
}

void display_results(Candidate candidates[], int size) {
    for (int i = 0; i < size; i++) {
        printf("\n%s received %d votes.", candidates[i].candidate, candidates[i].votes);
    }
}