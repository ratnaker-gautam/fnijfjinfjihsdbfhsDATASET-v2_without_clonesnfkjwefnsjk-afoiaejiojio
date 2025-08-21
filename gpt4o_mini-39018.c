//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 5
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int vote_count;
} Candidate;

typedef struct {
    char voter_id[10];
    int voted; // 0: no, 1: yes
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int total_candidates = 0;
int total_voters = 0;

void initialize_candidates() {
    strcpy(candidates[0].name, "Alice");
    strcpy(candidates[1].name, "Bob");
    strcpy(candidates[2].name, "Charlie");
    strcpy(candidates[3].name, "Diana");
    strcpy(candidates[4].name, "Eve");
    total_candidates = 5;
    for (int i = 0; i < total_candidates; i++) {
        candidates[i].vote_count = 0;
    }
}

void initialize_voters() {
    for (int i = 0; i < MAX_VOTERS; i++) {
        voters[i].voted = 0;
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

void vote(char *voter_id, int candidate_index) {
    int voter_index = find_voter(voter_id);
    
    if (voter_index == -1) {
        // New voter
        if (total_voters < MAX_VOTERS) {
            strcpy(voters[total_voters].voter_id, voter_id);
            voters[total_voters].voted = 1;
            total_voters++;
        } else {
            printf("Error: Maximum number of voters reached.\n");
            return;
        }
    } else if (voters[voter_index].voted) {
        printf("Error: Voter %s has already voted!\n", voter_id);
        return;
    }
    
    voters[voter_index].voted = 1;
    candidates[candidate_index].vote_count++;
    printf("Voter %s voted successfully for %s.\n", voter_id, candidates[candidate_index].name);
}

void display_results() {
    printf("\n--- Voting Results ---\n");
    for (int i = 0; i < total_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].vote_count);
    }
}

int main() {
    int option;
    char voter_id[10];
    
    initialize_candidates();
    initialize_voters();
    
    while (1) {
        printf("\n--- Electronic Voting System ---\n");
        printf("1. Vote\n");
        printf("2. Display Results\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);
        
        switch (option) {
            case 1: {
                printf("Enter voter ID: ");
                scanf("%s", voter_id);
                printf("Choose a candidate to vote for:\n");
                for (int i = 0; i < total_candidates; i++) {
                    printf("%d. %s\n", i + 1, candidates[i].name);
                }
                int candidate_choice;
                printf("Your choice: ");
                scanf("%d", &candidate_choice);
                
                if (candidate_choice < 1 || candidate_choice > total_candidates) {
                    printf("Invalid candidate choice. Please try again.\n");
                } else {
                    vote(voter_id, candidate_choice - 1);
                }
                break;
            }
            case 2:
                display_results();
                break;
            case 3:
                printf("Exiting the voting system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    
    return 0;
}