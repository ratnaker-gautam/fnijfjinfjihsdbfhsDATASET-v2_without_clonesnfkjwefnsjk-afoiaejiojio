//Code Llama-13B DATASET v1.0 Category: Electronic Voting System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[30];
    int votes;
} Candidate;

typedef struct {
    char name[30];
    char password[30];
} Voter;

void print_menu() {
    printf("Welcome to the Electronic Voting System!\n");
    printf("1. Register as a voter\n");
    printf("2. Vote for a candidate\n");
    printf("3. View results\n");
    printf("4. Exit\n");
}

int main() {
    srand(time(NULL));

    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];

    int num_candidates = 0;
    int num_voters = 0;

    print_menu();

    while (1) {
        int choice = get_input();

        switch (choice) {
            case 1:
                register_voter(voters, num_voters);
                break;
            case 2:
                vote_for_candidate(candidates, num_candidates, voters, num_voters);
                break;
            case 3:
                view_results(candidates, num_candidates);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

int get_input() {
    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}

void register_voter(Voter *voters, int num_voters) {
    if (num_voters >= MAX_VOTERS) {
        printf("Maximum number of voters reached!\n");
        return;
    }

    printf("Enter your name: ");
    scanf("%s", voters[num_voters].name);

    printf("Enter your password: ");
    scanf("%s", voters[num_voters].password);

    num_voters++;
}

void vote_for_candidate(Candidate *candidates, int num_candidates, Voter *voters, int num_voters) {
    if (num_voters == 0) {
        printf("No voters registered!\n");
        return;
    }

    if (num_candidates == 0) {
        printf("No candidates available!\n");
        return;
    }

    int voter_index = rand() % num_voters;
    Voter *voter = &voters[voter_index];

    printf("Voter: %s\n", voter->name);

    int candidate_index = rand() % num_candidates;
    Candidate *candidate = &candidates[candidate_index];

    printf("Candidate: %s\n", candidate->name);

    if (strcmp(voter->password, candidate->name) == 0) {
        candidate->votes++;
        printf("Vote cast successfully!\n");
    } else {
        printf("Invalid vote!\n");
    }
}

void view_results(Candidate *candidates, int num_candidates) {
    if (num_candidates == 0) {
        printf("No candidates available!\n");
        return;
    }

    printf("Candidates:\n");

    for (int i = 0; i < num_candidates; i++) {
        Candidate *candidate = &candidates[i];
        printf("%s: %d\n", candidate->name, candidate->votes);
    }
}