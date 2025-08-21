//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 50
#define VOTE_SIZE 32

typedef struct {
    char name[VOTE_SIZE];
    int vote;
} Vote;

typedef struct {
    char name[VOTE_SIZE];
    int votes;
} Candidate;

void register_voter(char voters[MAX_VOTERS][VOTE_SIZE], int *num_voters) {
    printf("Please enter your name: ");
    scanf("%s", voters[*num_voters]);
    (*num_voters)++;
}

void register_candidate(Candidate candidates[MAX_CANDIDATES], char candidate_name[VOTE_SIZE]) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        if (strcmp(candidates[i].name, "") == 0) {
            strcpy(candidates[i].name, candidate_name);
            candidates[i].votes = 0;
            break;
        }
    }

    if (i == MAX_CANDIDATES) {
        printf("Maximum number of candidates reached!\n");
    }
}

void vote(Vote votes[MAX_VOTERS], Candidate candidates[MAX_CANDIDATES], int num_voters, int num_candidates) {
    int voter_index, candidate_index;
    char voter_name[VOTE_SIZE], candidate_name[VOTE_SIZE];

    printf("Enter your name to vote: ");
    scanf("%s", voter_name);

    for (voter_index = 0; voter_index < num_voters; voter_index++) {
        if (strcmp(voter_name, votes[voter_index].name) == 0) {
            printf("You have already voted! Try again.\n");
            return;
        }
    }

    printf("Enter the name of the candidate you want to vote for: ");
    scanf("%s", candidate_name);

    for (candidate_index = 0; candidate_index < num_candidates; candidate_index++) {
        if (strcmp(candidate_name, candidates[candidate_index].name) == 0) {
            votes[num_voters].name[0] = '\0';
            strcpy(votes[num_voters].name, voter_name);
            votes[num_voters].vote = candidate_index;
            candidates[candidate_index].votes++;
            num_voters++;
            printf("Thank you for voting!\n");
            return;
        }
    }

    printf("Invalid candidate name! Try again.\n");
}

void display_results(Candidate candidates[MAX_CANDIDATES], int num_candidates) {
    int i;
    printf("\n---------------------\n");
    printf("| Candidate Results   |\n");
    printf("---------------------|\n");

    for (i = 0; i < num_candidates; i++) {
        printf("| %s        | %d votes |\n", candidates[i].name, candidates[i].votes);
    }

    printf("---------------------|\n");
}

int main() {
    srand(time(NULL));
    int num_voters = 0, num_candidates = 0;
    Vote votes[MAX_VOTERS];
    Candidate candidates[MAX_CANDIDATES];

    printf("Welcome to the Surprising Electronic Voting System!\n");
    printf("------------------------------------------------\n");

    while (num_candidates < 1) {
        register_candidate(candidates, "Candidate A");
    }

    while (num_voters < MAX_VOTERS) {
        register_voter(votes, &num_voters);
    }

    printf("\n--- Voting Session ---\n");

    while (num_voters > 0) {
        vote(votes, candidates, num_voters, num_candidates);
        num_voters--;
    }

    printf("\n--- Results ---\n");
    display_results(candidates, num_candidates);

    return 0;
}