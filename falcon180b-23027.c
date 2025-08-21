//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTE_LENGTH 1000

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int vote[MAX_CANDIDATES];
} voter_t;

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int vote_count;
} candidate_t;

int main() {
    FILE *fp;
    char filename[MAX_VOTE_LENGTH];
    char line[MAX_VOTE_LENGTH];
    int i, j, k;
    voter_t voters[MAX_VOTERS];
    candidate_t candidates[MAX_CANDIDATES];

    // Initialize all candidates with zero votes
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].name[0] = '\0';
        candidates[i].vote_count = 0;
    }

    // Read in the list of candidates from a file
    printf("Enter the name of the candidate list file: ");
    scanf("%s", filename);
    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    i = 0;
    while (fgets(line, MAX_VOTE_LENGTH, fp)!= NULL) {
        if (i >= MAX_CANDIDATES) {
            printf("Error: too many candidates.\n");
            exit(1);
        }
        strcpy(candidates[i].name, line);
        i++;
    }

    fclose(fp);

    // Read in the votes from a file
    printf("Enter the name of the vote file: ");
    scanf("%s", filename);
    fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    i = 0;
    while (fgets(line, MAX_VOTE_LENGTH, fp)!= NULL) {
        if (i >= MAX_VOTERS) {
            printf("Error: too many voters.\n");
            exit(1);
        }
        strcpy(voters[i].name, line);
        j = 0;
        while (fgets(line, MAX_VOTE_LENGTH, fp)!= NULL) {
            if (j >= MAX_CANDIDATES) {
                printf("Error: too many candidates in vote.\n");
                exit(1);
            }
            voters[i].vote[j] = atoi(line);
            j++;
        }
        i++;
    }

    fclose(fp);

    // Count the votes for each candidate
    for (i = 0; i < MAX_CANDIDATES; i++) {
        for (j = 0; j < MAX_VOTERS; j++) {
            if (strcmp(voters[j].name, candidates[i].name) == 0) {
                candidates[i].vote_count++;
                break;
            }
        }
    }

    // Print the results
    printf("Election Results:\n");
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].vote_count > 0) {
            printf("%s received %d votes.\n", candidates[i].name, candidates[i].vote_count);
        }
    }

    return 0;
}