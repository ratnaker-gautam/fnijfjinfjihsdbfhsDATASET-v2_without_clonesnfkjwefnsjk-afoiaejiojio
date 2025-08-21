//GEMINI-pro DATASET v1.0 Category: Electronic Voting System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of candidates and voters
#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

// Structure to store the candidate information
typedef struct {
    char name[50];
    int votes;
} Candidate;

// Structure to store the voter information
typedef struct {
    char name[50];
    int voted;
} Voter;

// Array to store the candidates
Candidate candidates[MAX_CANDIDATES];

// Array to store the voters
Voter voters[MAX_VOTERS];

// Function to add a candidate
void add_candidate(char *name) {
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] == '\0') {
            strcpy(candidates[i].name, name);
            candidates[i].votes = 0;
            return;
        }
    }
    printf("Error: Maximum number of candidates reached.\n");
}

// Function to add a voter
void add_voter(char *name) {
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].name[0] == '\0') {
            strcpy(voters[i].name, name);
            voters[i].voted = 0;
            return;
        }
    }
    printf("Error: Maximum number of voters reached.\n");
}

// Function to display the candidates
void display_candidates() {
    printf("Candidates:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].name[0] != '\0') {
            printf("%d. %s\n", i + 1, candidates[i].name);
        }
    }
}

// Function to display the voters
void display_voters() {
    printf("Voters:\n");
    for (int i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].name[0] != '\0') {
            printf("%d. %s\n", i + 1, voters[i].name);
        }
    }
}

// Function to cast a vote
void cast_vote(int voter_index, int candidate_index) {
    if (voter_index < 0 || voter_index >= MAX_VOTERS) {
        printf("Error: Invalid voter index.\n");
        return;
    }
    if (candidate_index < 0 || candidate_index >= MAX_CANDIDATES) {
        printf("Error: Invalid candidate index.\n");
        return;
    }
    if (voters[voter_index].voted) {
        printf("Error: Voter has already voted.\n");
        return;
    }
    candidates[candidate_index].votes++;
    voters[voter_index].voted = 1;
}

// Function to count the votes
void count_votes() {
    int max_votes = 0;
    int winner_index = -1;
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            winner_index = i;
        }
    }
    if (winner_index == -1) {
        printf("Error: No votes cast.\n");
        return;
    }
    printf("The winner is: %s\n", candidates[winner_index].name);
}

// Main function
int main() {
    int choice;
    char name[50];
    int index;

    // Add some sample candidates
    add_candidate("John Doe");
    add_candidate("Jane Doe");
    add_candidate("Bob Smith");

    // Add some sample voters
    add_voter("Alice");
    add_voter("Bob");
    add_voter("Carol");

    while (1) {
        // Display the menu
        printf("\nElectronic Voting System\n");
        printf("-------------------------\n");
        printf("1. Add a candidate\n");
        printf("2. Add a voter\n");
        printf("3. Display candidates\n");
        printf("4. Display voters\n");
        printf("5. Cast a vote\n");
        printf("6. Count votes\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Handle the user's choice
        switch (choice) {
            case 1:
                printf("Enter the candidate's name: ");
                scanf("%s", name);
                add_candidate(name);
                break;
            case 2:
                printf("Enter the voter's name: ");
                scanf("%s", name);
                add_voter(name);
                break;
            case 3:
                display_candidates();
                break;
            case 4:
                display_voters();
                break;
            case 5:
                printf("Enter the voter's index: ");
                scanf("%d", &index);
                printf("Enter the candidate's index: ");
                scanf("%d", &index);
                cast_vote(index - 1, index - 1);
                break;
            case 6:
                count_votes();
                break;
            case 7:
                exit(0);
            default:
                printf("Error: Invalid choice.\n");
        }
    }

    return 0;
}