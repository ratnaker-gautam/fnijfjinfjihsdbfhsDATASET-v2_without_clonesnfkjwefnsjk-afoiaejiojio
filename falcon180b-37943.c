//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

typedef struct {
    char name[50];
    int votes;
} candidate;

candidate candidates[MAX_CANDIDATES];

void initialize() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void add_candidate(char *name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            printf("Candidate %s already exists.\n", name);
            return;
        }
    }
    strcpy(candidates[i].name, name);
    candidates[i].votes = 0;
    printf("Candidate %s added.\n", name);
}

void vote(int voter_id, char *candidate_name) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, candidate_name) == 0) {
            candidates[i].votes++;
            printf("Vote for %s by voter %d counted.\n", candidate_name, voter_id);
            return;
        }
    }
    printf("Candidate %s not found.\n", candidate_name);
}

void display_results() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s - %d votes\n", i+1, candidates[i].name, candidates[i].votes);
    }
}

int main() {
    srand(time(NULL));
    initialize();

    int choice, voter_id;
    char candidate_name[50];

    do {
        printf("Electronic Voting System\n");
        printf("1. Add Candidate\n");
        printf("2. Vote\n");
        printf("3. Display Results\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter candidate name: ");
                scanf("%s", candidate_name);
                add_candidate(candidate_name);
                break;
            case 2:
                printf("Enter voter ID: ");
                scanf("%d", &voter_id);
                printf("Enter candidate name: ");
                scanf("%s", candidate_name);
                vote(voter_id, candidate_name);
                break;
            case 3:
                display_results();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}