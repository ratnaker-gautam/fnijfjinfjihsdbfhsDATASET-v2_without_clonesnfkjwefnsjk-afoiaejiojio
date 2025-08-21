//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Define the structure of a candidate
typedef struct {
    char name[50];
    int votes;
} candidate_t;

// Define the structure of a voter
typedef struct {
    char name[50];
    int voted;
} voter_t;

// Define the array of candidates
candidate_t candidates[MAX_CANDIDATES];

// Define the array of voters
voter_t voters[MAX_VOTERS];

// Initialize the system
void init_system() {
    // Initialize the candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        strcpy(candidates[i].name, "Candidate ");
        candidates[i].name[strlen(candidates[i].name) + 1] = '0' + i;
        candidates[i].votes = 0;
    }

    // Initialize the voters
    for (int i = 0; i < MAX_VOTERS; i++) {
        strcpy(voters[i].name, "Voter ");
        voters[i].name[strlen(voters[i].name) + 1] = '0' + i;
        voters[i].voted = 0;
    }
}

// Print the menu
void print_menu() {
    printf("Electronic Voting System\n");
    printf("------------------------\n");
    printf("1. Vote\n");
    printf("2. View results\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
}

// Get the input from the user
int get_input() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

// Vote for a candidate
void vote() {
    // Check if the voter has already voted
    char voter_name[50];
    printf("Enter your name: ");
    scanf("%s", voter_name);
    int voter_index = -1;
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (strcmp(voters[i].name, voter_name) == 0) {
            voter_index = i;
            break;
        }
    }
    if (voter_index == -1) {
        printf("Invalid voter\n");
        return;
    }
    if (voters[voter_index].voted == 1) {
        printf("You have already voted\n");
        return;
    }

    // Print the list of candidates
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }

    // Get the candidate index from the user
    int candidate_index;
    printf("Enter the candidate number: ");
    scanf("%d", &candidate_index);

    // Increment the vote count for the candidate
    candidates[candidate_index - 1].votes++;

    // Mark the voter as having voted
    voters[voter_index].voted = 1;
}

// View the results
void view_results() {
    // Print the list of candidates and their vote counts
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

// Main function
int main() {
    // Initialize the system
    init_system();

    // Run the main loop
    int choice;
    do {
        // Print the menu
        print_menu();

        // Get the input from the user
        choice = get_input();

        // Process the user's choice
        switch (choice) {
            case 1:
                vote();
                break;
            case 2:
                view_results();
                break;
            case 3:
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 3);

    return 0;
}