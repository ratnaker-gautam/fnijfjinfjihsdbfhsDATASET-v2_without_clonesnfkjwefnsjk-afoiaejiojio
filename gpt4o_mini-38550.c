//GPT-4o-mini DATASET v1.0 Category: Electronic Voting System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VOTERS 100
#define MAX_CANDIDATES 5
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int votes;
} Candidate;

typedef struct {
    char voters[MAX_VOTERS][NAME_LENGTH];
    int count;
} VoterRegistry;

void init_candidates(Candidate candidates[], int *candidate_count) {
    strcpy(candidates[0].name, "Romeo");
    strcpy(candidates[1].name, "Juliet");
    strcpy(candidates[2].name, "Mercutio");
    strcpy(candidates[3].name, "Tybalt");
    strcpy(candidates[4].name, "Benvolio");
    
    *candidate_count = 5;
}

void display_candidates(Candidate candidates[], int candidate_count) {
    printf("Candidates for the Throne of Verona:\n");
    for (int i = 0; i < candidate_count; i++) {
        printf("%d. %s\n", i + 1, candidates[i].name);
    }
}

int is_voter_registered(VoterRegistry *registry, char *voter_name) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->voters[i], voter_name) == 0)
            return 1;
    }
    return 0;
}

void register_voter(VoterRegistry *registry, char *voter_name) {
    if (registry->count < MAX_VOTERS) {
        strcpy(registry->voters[registry->count], voter_name);
        registry->count++;
    }
}

void cast_vote(Candidate candidates[], int candidate_count, VoterRegistry *registry, char *voter_name) {
    int choice;
    printf("Dear %s, cast thy vote (1 to %d): ", voter_name, candidate_count);
    scanf("%d", &choice);
    
    if (choice < 1 || choice > candidate_count) {
        printf("Thou hast made an invalid choice!\n");
        return;
    }

    if (is_voter_registered(registry, voter_name)) {
        printf("Alas! Thou hast already voted!\n");
    } else {
        candidates[choice - 1].votes++;
        register_voter(registry, voter_name);
        printf("Thy vote for %s hath been cast!\n", candidates[choice - 1].name);
    }
}

void display_results(Candidate candidates[], int candidate_count) {
    printf("\nElection Results:\n");
    for (int i = 0; i < candidate_count; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void declare_winner(Candidate candidates[], int candidate_count) {
    int max_votes = -1;
    char winner[NAME_LENGTH];

    for (int i = 0; i < candidate_count; i++) {
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
            strcpy(winner, candidates[i].name);
        }
    }
    
    printf("\nThe winner is: %s with %d votes!\n", winner, max_votes);
}

int main() {
    Candidate candidates[MAX_CANDIDATES];
    VoterRegistry registry = { .count = 0 };
    int candidate_count;

    init_candidates(candidates, &candidate_count);
    
    int voters = 0;
    char voter_name[NAME_LENGTH];

    printf("Welcome to the Verona Electronic Voting System!\n");
    
    while (1) {
        printf("Enter thy name (or 'exit' to leave): ");
        scanf("%s", voter_name);
        
        if (strcmp(voter_name, "exit") == 0) {
            break;
        }

        cast_vote(candidates, candidate_count, &registry, voter_name);
        voters++;
    }

    display_results(candidates, candidate_count);
    declare_winner(candidates, candidate_count);

    return 0;
}