//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} candidate;

candidate candidates[MAX_CANDIDATES];
int num_candidates;

void add_candidate(char* name) {
    int i;
    for (i = 0; i < num_candidates; i++) {
        if (strcmp(name, candidates[i].name) == 0) {
            return;
        }
    }
    strcpy(candidates[num_candidates].name, name);
    candidates[num_candidates].votes = 0;
    num_candidates++;
}

void vote(char* voter_name, int candidate_index) {
    int i;
    for (i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, candidates[candidate_index].name) == 0) {
            candidates[i].votes++;
            break;
        }
    }
}

void print_results() {
    int i;
    printf("Election Results:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    char input[100];
    int voter_index = 0;
    int candidate_index;
    int valid_input = 0;

    printf("Welcome to the Electronic Voting System!\n\n");

    // Add candidates
    while (1) {
        printf("Enter the name of a candidate (or type 'done' to finish): ");
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, "done") == 0) {
            break;
        }
        add_candidate(input);
    }

    // Vote
    while (1) {
        printf("\nEnter your name: ");
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strcmp(input, "done") == 0) {
            break;
        }
        printf("Enter the number of the candidate you want to vote for: ");
        scanf("%d", &candidate_index);
        vote(input, candidate_index);
        voter_index++;
    }

    // Print results
    print_results();

    return 0;
}