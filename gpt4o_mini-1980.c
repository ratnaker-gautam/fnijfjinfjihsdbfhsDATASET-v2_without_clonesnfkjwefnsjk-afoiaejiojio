//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 5
#define VOTING_TIME 300 // in seconds

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char name[50];
    int has_voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];

int total_voters = 0;
int total_candidates = 0;

void display_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < total_candidates; i++) {
        printf("%d. %s - Votes: %d\n", i + 1, candidates[i].name, candidates[i].votes);
    }
}

void add_candidate() {
    if (total_candidates < MAX_CANDIDATES) {
        printf("Enter candidate name: ");
        scanf("%s", candidates[total_candidates].name);
        candidates[total_candidates].votes = 0;
        total_candidates++;
        printf("Candidate added successfully!\n");
    } else {
        printf("Candidate limit reached!\n");
    }
}

void add_voter() {
    if (total_voters < MAX_VOTERS) {
        printf("Enter voter name: ");
        scanf("%s", voters[total_voters].name);
        voters[total_voters].has_voted = 0;
        total_voters++;
        printf("Voter added successfully!\n");
    } else {
        printf("Voter limit reached!\n");
    }
}

void cast_vote() {
    char voter_name[50];
    printf("Enter your name: ");
    scanf("%s", voter_name);
    
    for (int i = 0; i < total_voters; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            if (voters[i].has_voted) {
                printf("You have already voted!\n");
                return;
            }
            voters[i].has_voted = 1;

            display_candidates();
            int choice;
            printf("Select candidate number: ");
            scanf("%d", &choice);

            if (choice > 0 && choice <= total_candidates) {
                candidates[choice - 1].votes++;
                printf("Vote cast successfully for %s!\n", candidates[choice - 1].name);
            } else {
                printf("Invalid candidate selection!\n");
            }
            return;
        }
    }
    printf("Voter not found!\n");
}

void display_results() {
    printf("Election Results:\n");
    for (int i = 0; i < total_candidates; i++) {
        printf("%s - Votes: %d\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    int choice;
    time_t start_time = time(NULL);

    while (1) {
        printf("\nElectronic Voting System\n");
        printf("1. Add Candidate\n");
        printf("2. Add Voter\n");
        printf("3. Cast Vote\n");
        printf("4. Display Results\n");
        printf("5. Exit\n");
        
        printf("Enter your choice: ");
        scanf("%d", &choice);

        time_t current_time = time(NULL);
        if (difftime(current_time, start_time) > VOTING_TIME) {
            printf("Voting period has ended!\n");
            break;
        }

        switch (choice) {
            case 1:
                add_candidate();
                break;
            case 2:
                add_voter();
                break;
            case 3:
                cast_vote();
                break;
            case 4:
                display_results();
                break;
            case 5:
                printf("Exiting the system!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    display_results();
    return 0;
}