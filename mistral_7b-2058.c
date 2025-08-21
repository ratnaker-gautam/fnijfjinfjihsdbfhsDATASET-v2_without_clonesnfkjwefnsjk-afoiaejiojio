//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTES 100

// Struct to represent a candidate
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Function to initialize candidates with zero votes
void init_candidates(Candidate *candidates) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "Candidate");
        candidates[i].votes = 0;
    }
}

// Function to display the current state of the voting system
void display_state(Candidate *candidates) {
    printf("\n-----------------------\n");
    printf("| Current Voting State |\n");
    printf("-----------------------\n");
    printf("| Total Votes Casted: %d |\n", get_total_votes(candidates));
    printf("-----------------------\n");
    printf("| Candidates           |\n");
    printf("-----------------------\n");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("| %-20s | %d votes (%d%%) |\n", candidates[i].name, candidates[i].votes, (int)(100.0 * candidates[i].votes / get_total_votes(candidates)));
    }
    printf("-----------------------\n");
}

// Function to get the total number of votes casted
int get_total_votes(Candidate *candidates) {
    int total = 0;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        total += candidates[i].votes;
    }
    return total;
}

// Function to process a single vote
void process_vote(Candidate *candidates, int vote) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (vote == i + 1) {
            candidates[i].votes++;
            break;
        }
    }
}

// Main function to run the electronic voting system
int main() {
    Candidate candidates[MAX_CANDIDATES];
    int choice, vote;

    // Initialize candidates with zero votes
    init_candidates(candidates);

    printf("\n*********************************\n");
    printf("| Welcome to the Happiness Vote! |\n");
    printf("*********************************\n");

    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1. Cast your vote\n");
        printf("2. Display current voting state\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your candidate number (1-5): ");
                scanf("%d", &vote);
                process_vote(candidates, vote);
                printf("Your vote has been registered!\n");
                break;

            case 2:
                display_state(candidates);
                break;

            case 3:
                printf("Goodbye! Thanks for participating in the Happiness Vote!\n");
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}