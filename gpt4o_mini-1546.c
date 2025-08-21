//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 5

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char voter_id[20];
    int has_voted; // 0: hasn't voted, 1: has voted
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int total_voters = 0;

void initialize_candidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Eve");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void register_voter(char *voter_id) {
    if (total_voters < MAX_VOTERS) {
        strcpy(voters[total_voters].voter_id, voter_id);
        voters[total_voters].has_voted = 0;
        total_voters++;
        printf("Voter %s registered successfully.\n", voter_id);
    } else {
        printf("Voter registration limit reached!\n");
    }
}

int find_voter(char *voter_id) {
    for (int i = 0; i < total_voters; i++) {
        if (strcmp(voters[i].voter_id, voter_id) == 0) {
            return i;
        }
    }
    return -1; // Voter not found
}

void cast_vote(char *voter_id, int candidate_index) {
    int voter_index = find_voter(voter_id);
    if (voter_index == -1) {
        printf("Voter not registered.\n");
    } else if (voters[voter_index].has_voted) {
        printf("Voter %s has already voted.\n", voter_id);
    } else {
        candidates[candidate_index].votes++;
        voters[voter_index].has_voted = 1;
        printf("Vote cast for %s by voter %s.\n", candidates[candidate_index].name, voter_id);
    }
}

void display_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    initialize_candidates();

    char command[100];
    printf("Welcome to the Electronic Voting System!\n");

    while (1) {
        printf("\nEnter command (register/vote/results/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "register") == 0) {
            char voter_id[20];
            printf("Enter voter ID: ");
            scanf("%s", voter_id);
            getchar(); // consume newline
            register_voter(voter_id);
        } else if (strcmp(command, "vote") == 0) {
            char voter_id[20];
            int candidate_number;
            printf("Enter voter ID: ");
            scanf("%s", voter_id);
            printf("Enter candidate number (0-4): ");
            scanf("%d", &candidate_number);
            getchar(); // consume newline
            if (candidate_number >= 0 && candidate_number < MAX_CANDIDATES) {
                cast_vote(voter_id, candidate_number);
            } else {
                printf("Invalid candidate number!\n");
            }
        } else if (strcmp(command, "results") == 0) {
            display_results();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Electronic Voting System. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}