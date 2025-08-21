//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 3
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char voter_id[20];
    int hasVoted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int total_votes = 0;

void initialize_candidates() {
    strcpy(candidates[0].name, "Alice");
    candidates[0].votes = 0;
    
    strcpy(candidates[1].name, "Bob");
    candidates[1].votes = 0;
    
    strcpy(candidates[2].name, "Charlie");
    candidates[2].votes = 0;
}

void display_candidates() {
    printf("\nCandidates:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

void cast_vote(int voter_index) {
    int choice;
    
    display_candidates();
    printf("Select candidate to vote for (1-%d): ", MAX_CANDIDATES);
    scanf("%d", &choice);
    
    if (choice < 1 || choice > MAX_CANDIDATES) {
        printf("Invalid choice. Vote not counted.\n");
        return;
    }
    
    candidates[choice - 1].votes++;
    voters[voter_index].hasVoted = 1;
    total_votes++;
    
    printf("Vote for %s recorded successfully.\n", candidates[choice - 1].name);
}

void display_results() {
    printf("\nElection Results:\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
    
    printf("Total votes cast: %d\n", total_votes);
}

int main() {
    initialize_candidates();
    int num_voters = 0;

    printf("Welcome to the Electronic Voting System!\n");

    while (1) {
        if (num_voters >= MAX_VOTERS) {
            printf("Maximum number of voters reached.\n");
            break;
        }

        char voter_id[20];
        
        printf("\nEnter your voter ID (or 'exit' to stop): ");
        scanf("%s", voter_id);
        
        if (strcmp(voter_id, "exit") == 0) {
            break;
        }

        int voter_index = -1;
        for (int i = 0; i < num_voters; i++) {
            if (strcmp(voters[i].voter_id, voter_id) == 0) {
                voter_index = i;
                break;
            }
        }

        if (voter_index == -1) {
            strcpy(voters[num_voters].voter_id, voter_id);
            voters[num_voters].hasVoted = 0;
            voter_index = num_voters;
            num_voters++;
        }

        if (voters[voter_index].hasVoted) {
            printf("You have already voted, %s.\n", voter_id);
        } else {
            cast_vote(voter_index);
        }
    }

    display_results();
    return 0;
}