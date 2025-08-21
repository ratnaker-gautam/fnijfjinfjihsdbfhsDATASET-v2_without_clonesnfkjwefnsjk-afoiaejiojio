//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define MAX_VOTES_PER_VOTER 1

typedef struct {
    char name[50];
    int votes[MAX_CANDIDATES];
} candidate;

typedef struct {
    char name[50];
    int voter_id;
    int vote_cast;
} voter;

int main() {
    int i, j, k, n, choice, total_votes[MAX_CANDIDATES] = {0};
    char ch;
    FILE *fp;
    time_t t;
    struct tm *tm;
    candidate candidates[MAX_CANDIDATES] = {{"Candidate 1", 0}, {"Candidate 2", 0}, {"Candidate 3", 0}, {"Candidate 4", 0}, {"Candidate 5", 0}};
    voter voters[MAX_VOTERS] = {{"Voter 1", 1, 0}, {"Voter 2", 2, 0}, {"Voter 3", 3, 0}, {"Voter 4", 4, 0}, {"Voter 5", 5, 0}};

    srand(time(NULL));
    for (i = 0; i < MAX_CANDIDATES; i++) {
        for (j = 0; j < MAX_VOTES_PER_VOTER; j++) {
            candidates[i].votes[j] = rand() % 100;
            total_votes[i] += candidates[i].votes[j];
        }
    }

    fp = fopen("votes.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        exit(0);
    }

    fprintf(fp, "Election Results:\n");
    fprintf(fp, "===================\n");
    for (i = 0; i < MAX_CANDIDATES; i++) {
        fprintf(fp, "Candidate %d: %s\n", i + 1, candidates[i].name);
        fprintf(fp, "Total votes: %d\n", total_votes[i]);
        fprintf(fp, "Votes:\n");
        for (j = 0; j < MAX_VOTES_PER_VOTER; j++) {
            fprintf(fp, "%d\n", candidates[i].votes[j]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);

    return 0;
}