//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES_PER_VOTER 10
#define MAX_VOTE_LENGTH 20

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int vote_count;
} Candidate;

typedef struct {
    char name[MAX_VOTE_LENGTH];
    int vote_count;
} Voter;

void generate_candidates(Candidate candidates[MAX_CANDIDATES]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "Candidate ");
        int random_number = rand() % 100;
        char random_string[3];
        sprintf(random_string, "%d", random_number);
        strcat(candidates[i].name, random_string);
    }
}

void generate_voters(Voter voters[MAX_VOTERS]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].name, "Voter ");
        int random_number = rand() % 100;
        char random_string[3];
        sprintf(random_string, "%d", random_number);
        strcat(voters[i].name, random_string);
    }
}

void print_candidates(Candidate candidates[MAX_CANDIDATES]) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s\n", candidates[i].name);
    }
}

void print_voters(Voter voters[MAX_VOTERS]) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        printf("%s\n", voters[i].name);
    }
}

void vote(Candidate candidates[MAX_CANDIDATES], Voter voters[MAX_VOTERS], int voter_id) {
    printf("Voter %s has voted:\n", voters[voter_id].name);
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s ", candidates[i].name);
    }
    printf("\n");
}

int main() {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];

    generate_candidates(candidates);
    generate_voters(voters);

    printf("Welcome to the Electronic Voting System!\n");
    printf("Please enter your voter ID: ");
    int voter_id;
    scanf("%d", &voter_id);

    if (voter_id >= MAX_VOTERS) {
        printf("Invalid voter ID.\n");
        return 1;
    }

    printf("Please enter the number of votes you want to cast: ");
    int num_votes;
    scanf("%d", &num_votes);

    if (num_votes > MAX_VOTES_PER_VOTER) {
        printf("Invalid number of votes.\n");
        return 1;
    }

    for (int i = 0; i < num_votes; i++) {
        printf("Please enter the ID of the candidate you want to vote for: ");
        int candidate_id;
        scanf("%d", &candidate_id);

        if (candidate_id >= MAX_CANDIDATES) {
            printf("Invalid candidate ID.\n");
            return 1;
        }

        candidates[candidate_id].vote_count++;
        vote(candidates, voters, voter_id);
    }

    return 0;
}