//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CANDIDATES 5
#define NUM_VOTERS 100

struct candidate {
    char name[50];
    int votes;
};

void print_menu() {
    printf("Menu:\n");
    printf("1. Vote\n");
    printf("2. View Results\n");
    printf("3. Exit\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    struct candidate candidates[NUM_CANDIDATES]; // Array of candidates
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        sprintf(candidates[i].name, "Candidate %d", i + 1); // Initialize candidate names
        candidates[i].votes = 0; // Initialize candidate votes
    }

    int choice;
    do {
        print_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Vote
                int voter_choice;
                printf("Enter your choice (1-%d): ", NUM_CANDIDATES);
                scanf("%d", &voter_choice);
                candidates[voter_choice - 1].votes++; // Increment candidate's vote count
                break;
            case 2: // View Results
                printf("Results:\n");
                for (int i = 0; i < NUM_CANDIDATES; i++) {
                    printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
                }
                break;
            case 3: // Exit
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}