//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define MAX_NAME_LENGTH 50
#define FILENAME "votes.txt"

typedef struct {
    char name[MAX_NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char voter_id[MAX_NAME_LENGTH];
} Voter;

void initialize_candidates(Candidate candidates[]) {
    strcpy(candidates[0].name, "Candidate A");
    strcpy(candidates[1].name, "Candidate B");
    strcpy(candidates[2].name, "Candidate C");
    strcpy(candidates[3].name, "Candidate D");
    strcpy(candidates[4].name, "Candidate E");
    
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void cast_vote(Candidate candidates[], Voter voters[], int *voter_count) {
    char voter_id[MAX_NAME_LENGTH];
    
    printf("Enter your Voter ID: ");
    scanf("%s", voter_id);
    
    for (int i = 0; i < *voter_count; i++) {
        if (strcmp(voters[i].voter_id, voter_id) == 0) {
            printf("You have already voted!\n");
            return;
        }
    }

    strcpy(voters[*voter_count].voter_id, voter_id);
    (*voter_count)++;

    printf("Choose a candidate to vote for:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
    
    int choice;
    do {
        printf("Enter your choice (1-%d): ", MAX_CANDIDATES);
        scanf("%d", &choice);
    } while (choice < 1 || choice > MAX_CANDIDATES);

    candidates[choice - 1].votes++;
    printf("Vote cast successfully for %s!\n", candidates[choice - 1].name);

    FILE *file = fopen(FILENAME, "a");
    if (file != NULL) {
        fprintf(file, "%s voted for %s\n", voter_id, candidates[choice - 1].name);
        fclose(file);
    } else {
        perror("Unable to open file");
    }
}

void display_results(Candidate candidates[]) {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    Candidate candidates[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int voter_count = 0;
    int choice;

    initialize_candidates(candidates);

    while (1) {
        printf("\nElectronic Voting System\n");
        printf("1. Cast a Vote\n");
        printf("2. Display Results\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                cast_vote(candidates, voters, &voter_count);
                break;
            case 2:
                display_results(candidates);
                break;
            case 3:
                printf("Exiting the voting system.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}