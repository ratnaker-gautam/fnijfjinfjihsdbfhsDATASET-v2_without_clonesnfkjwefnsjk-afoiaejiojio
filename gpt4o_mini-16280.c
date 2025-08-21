//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100
#define PASSWORD "cyberpunk2023"

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char voter_id[20];
    int has_voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int voter_count = 0;

void init_candidates() {
    strcpy(candidates[0].name, "Nova");
    strcpy(candidates[1].name, "Zephyr");
    strcpy(candidates[2].name, "Cypher");
    strcpy(candidates[3].name, "Vortex");
    strcpy(candidates[4].name, "Echo");

    for (int i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
    }
}

void print_candidates() {
    printf("\nCandidates:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s - Votes: %d\n", i + 1, candidates[i].name, candidates[i].votes);
    }
}

int authenticate() {
    char input_password[50];
    printf("Enter admin password: ");
    scanf("%s", input_password);
    
    if (strcmp(input_password, PASSWORD) == 0) {
        return 1;
    } else {
        printf("Authentication failed. Access denied.\n");
        return 0;
    }
}

void cast_vote() {
    if (voter_count >= MAX_VOTERS) {
        printf("Maximum voters reached.\n");
        return;
    }

    char voter_id[20];
    printf("Enter your Voter ID: ");
    scanf("%s", voter_id);

    for (int i = 0; i < voter_count; i++) {
        if (strcmp(voters[i].voter_id, voter_id) == 0 && voters[i].has_voted) {
            printf("You have already voted.\n");
            return;
        }
    }

    printf("Select a candidate to vote for (1-%d):\n", MAX_CANDIDATES);
    
    int choice;
    scanf("%d", &choice);
    
    if (choice < 1 || choice > MAX_CANDIDATES) {
        printf("Invalid choice. Vote unsuccessful.\n");
        return;
    }
    
    // Record the vote
    strcpy(voters[voter_count].voter_id, voter_id);
    voters[voter_count].has_voted = 1;
    candidates[choice - 1].votes++;
    voter_count++;

    printf("Vote for %s recorded. Thank you!\n", candidates[choice - 1].name);
}

void display_results() {
    printf("\nElection Results:\n");
    print_candidates();
}

int main() {
    srand(time(0));
    init_candidates();

    while (1) {
        printf("\n----- Cyberpunk Voting System -----\n");
        printf("1. Cast Vote\n");
        printf("2. Display Results\n");
        printf("3. Admin Login\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        
        int option;
        scanf("%d", &option);

        switch (option) {
            case 1:
                cast_vote();
                break;
            case 2:
                display_results();
                break;
            case 3:
                if (authenticate()) {
                    display_results();
                }
                break;
            case 4:
                printf("Exiting the voting system. Stay safe in the neon-lit streets!\n");
                exit(0);
            default:
                printf("Invalid option. Try again.\n");
        }
    }
    return 0;
}