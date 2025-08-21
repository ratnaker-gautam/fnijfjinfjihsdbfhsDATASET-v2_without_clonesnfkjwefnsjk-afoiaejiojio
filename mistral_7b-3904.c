//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#define MAX_VOTERS 100
#define MAX_CANDIDATES 5

typedef struct {
    int id;
    int candidate;
} Voter;

typedef struct {
    char name[20];
    int votes;
} Candidate;

Candidate candidates[MAX_CANDIDATES] = {{ "Candidate 1", 0 }, { "Candidate 2", 0 }, { "Candidate 3", 0 }, { "Candidate 4", 0 }, { "Candidate 5", 0 }};
Voter voters[MAX_VOTERS];
int num_voters = 0;

void print_candidates() {
    int i;
    printf("Current Number of Votes:\n");
    for(i = 0; i < MAX_CANDIDATES; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void register_voter(int id) {
    if(num_voters >= MAX_VOTERS) {
        printf("Error: Maximum number of voters reached.\n");
        return;
    }
    voters[num_voters].id = id;
    num_voters++;
}

void cast_vote(int id, int candidate) {
    int voter_index;
    for(voter_index = 0; voter_index < num_voters; voter_index++) {
        if(voters[voter_index].id == id) {
            if(voters[voter_index].candidate != 0) {
                printf("Error: Voter %d has already cast a vote.\n", id);
                return;
            }
            voters[voter_index].candidate = candidate;
            candidates[candidate].votes++;
            print_candidates();
            return;
        }
    }
    printf("Error: Voter %d not found.\n", id);
}

int main() {
    int i, id, candidate;
    for(i = 0; i < MAX_VOTERS; i++) {
        register_voter(i+1);
    }

    while(1) {
        printf("Enter voter ID: ");
        scanf("%d", &id);
        printf("Enter candidate ID: ");
        scanf("%d", &candidate);
        cast_vote(id, candidate);
    }

    return 0;
}