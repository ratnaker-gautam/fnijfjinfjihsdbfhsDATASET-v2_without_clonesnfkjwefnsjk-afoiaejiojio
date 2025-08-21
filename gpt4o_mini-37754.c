//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    int voter_id;
    int vote; // Stores candidate index voted for; -1 means voted
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int total_voters = 0;
int total_candidates = 0;

void add_candidate(const char *name) {
    if (total_candidates < MAX_CANDIDATES) {
        strncpy(candidates[total_candidates].name, name, sizeof(candidates[total_candidates].name) - 1);
        candidates[total_candidates].votes = 0;
        total_candidates++;
    } else {
        printf("Maximum candidates reached.\n");
    }
}

void register_voter(int voter_id) {
    if (total_voters < MAX_VOTERS) {
        voters[total_voters].voter_id = voter_id;
        voters[total_voters].vote = -1; // Not voted yet
        total_voters++;
    } else {
        printf("Maximum voters reached.\n");
    }
}

int cast_vote(int voter_id, int candidate_index) {
    for (int i = 0; i < total_voters; i++) {
        if (voters[i].voter_id == voter_id) {
            if (voters[i].vote == -1) { // Voter has not voted yet
                if (candidate_index >= 0 && candidate_index < total_candidates) {
                    voters[i].vote = candidate_index;
                    candidates[candidate_index].votes++;
                    return 1; // Vote cast successfully
                } else {
                    return -1; // Invalid candidate index
                }
            } else {
                return 0; // Voter has already voted
            }
        }
    }
    return -2; // Voter not found
}

void display_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < total_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void display_candidates() {
    printf("\nCandidates:\n");
    for (int i = 0; i < total_candidates; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int main() {
    int choice, voter_id, candidate_no;

    add_candidate("Alice");
    add_candidate("Bob");
    add_candidate("Charlie");
    add_candidate("Diana");
    add_candidate("Eve");

    printf("Welcome to the Electronic Voting System!\n");

    // Register voters
    for (voter_id = 1; voter_id <= MAX_VOTERS; voter_id++) {
        register_voter(voter_id);
    }

    while (1) {
        printf("\n1. Vote\n2. Display Results\n3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your voter ID (1 to %d): ", MAX_VOTERS);
                scanf("%d", &voter_id);
                display_candidates();
                printf("Choose a candidate (1 to %d): ", total_candidates);
                scanf("%d", &candidate_no);
                int result = cast_vote(voter_id, candidate_no - 1);

                if (result == 1) {
                    printf("Vote cast successfully!\n");
                } else if (result == 0) {
                    printf("You have already voted!\n");
                } else if (result == -1) {
                    printf("Invalid candidate selection!\n");
                } else if (result == -2) {
                    printf("Voter ID not found!\n");
                }
                break;

            case 2:
                display_results();
                break;

            case 3:
                printf("Exiting the voting system. Thank you!\n");
                exit(0);

            default:
                printf("Invalid choice! Please enter again.\n");
        }
        sleep(1); // Adding a delay for better output readability
    }

    return 0;
}