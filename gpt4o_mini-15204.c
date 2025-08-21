//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} Candidate;

typedef struct {
    char voter_id[50];
    int has_voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int candidate_count = 0;
int voter_count = 0;

void initialize_candidates() {
    printf("Welcome to the surreal world of voting...\n");
    for (int i = 0; i < MAX_CANDIDATES; i++) {
        printf("Enter the name of candidate %d (or 'exit' to finish): ", i + 1);
        fgets(candidates[i].name, sizeof(candidates[i].name), stdin);
        candidates[i].name[strcspn(candidates[i].name, "\n")] = 0; // Removing the newline character
        if (strcmp(candidates[i].name, "exit") == 0) {
            break;
        }
        candidates[i].votes = 0;
        candidate_count++;
    }
    printf("The candidates in this dimension of reality are:\n");
    for (int i = 0; i < candidate_count; i++) {
        printf("- %s\n", candidates[i].name);
    }
}

void register_voter() {
    printf("In this dreamlike realm, registering to vote...\n");
    if (voter_count >= MAX_VOTERS) {
        printf("Alas! No more voters can be registered in this canvas of chaos.\n");
        return;
    }
    printf("Enter your unique voter ID: ");
    fgets(voters[voter_count].voter_id, sizeof(voters[voter_count].voter_id), stdin);
    voters[voter_count].voter_id[strcspn(voters[voter_count].voter_id, "\n")] = 0; // Remove newline
    voters[voter_count].has_voted = 0;
    printf("You, a wanderer, are now registered to vote!\n");
    voter_count++;
}

int cast_vote() {
    printf("A riddle is presented: What is the color of the wind?\n");
    char answer[20];
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = 0; // Remove newline

    if (strcmp(answer, "invisible") == 0) {
        char voter_id[50];
        printf("Enter your voter ID: ");
        fgets(voter_id, sizeof(voter_id), stdin);
        voter_id[strcspn(voter_id, "\n")] = 0; // Remove newline

        for (int i = 0; i < voter_count; i++) {
            if (strcmp(voters[i].voter_id, voter_id) == 0 && voters[i].has_voted == 0) {
                printf("Choose a candidate by number (0 to %d): ", candidate_count - 1);
                for (int j = 0; j < candidate_count; j++) {
                    printf("%d: %s\n", j, candidates[j].name);
                }
                int choice;
                scanf("%d", &choice);
                while (getchar() != '\n'); // clear stdin buffer
                
                if (choice >= 0 && choice < candidate_count) {
                    candidates[choice].votes++;
                    voters[i].has_voted = 1; // Set the flag
                    printf("A vote has been cast for %s under the moonlight.\n", candidates[choice].name);
                    return 1;
                } else {
                    printf("The numbers you see are but mirages...\n");
                    return 0;
                }
            }
        }
        printf("You have already cast your enchanting vote, or your id is lost in the sands of time.\n");
        return 0;
    } else {
        printf("The answer eludes you; no vote shall be cast.\n");
        return 0;
    }
}

void display_results() {
    printf("The carnival of democracy... Results are shimmering in the twilight:\n");
    for (int i = 0; i < candidate_count; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

int main() {
    char continue_voting;

    initialize_candidates();

    do {
        register_voter();
        
        char vote_choice;
        printf("Would you like to vote? (y/n): ");
        scanf(" %c", &vote_choice);
        while (getchar() != '\n'); // clear stdin buffer
        
        if (vote_choice == 'y') {
            cast_vote();
        }

        printf("Would you like to continue registering voters? (y/n): ");
        scanf(" %c", &continue_voting);
        while (getchar() != '\n'); // clear stdin buffer
    } while (continue_voting == 'y');

    display_results();
    
    printf("And so we return to our waking state, pondering the choices made in this dream...\n");

    return 0;
}