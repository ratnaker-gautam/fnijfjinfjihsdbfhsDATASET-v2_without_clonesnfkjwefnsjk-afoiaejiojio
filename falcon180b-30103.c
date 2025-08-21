//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000
#define MAX_VOTES 10

typedef struct {
    char name[50];
    int votes[MAX_CANDIDATES];
} Voter;

typedef struct {
    char name[50];
    int votes;
} Candidate;

Voter voters[MAX_VOTERS];
Candidate candidates[MAX_CANDIDATES];
int num_candidates = 0;
int num_voters = 0;

void add_candidate(char* name) {
    strcpy(candidates[num_candidates].name, name);
    num_candidates++;
}

int find_candidate(char* name) {
    int i;
    for (i = 0; i < num_candidates; i++) {
        if (strcmp(candidates[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void add_vote(int candidate_index, int vote) {
    candidates[candidate_index].votes += vote;
}

void add_voter(char* name) {
    strcpy(voters[num_voters].name, name);
    num_voters++;
}

int find_voter(char* name) {
    int i;
    for (i = 0; i < num_voters; i++) {
        if (strcmp(voters[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        add_candidate("Candidate " + i);
    }
    int choice;
    while (1) {
        printf("1. Add voter\n2. Vote\n3. View results\n4. Exit\n");
        scanf("%d", &choice);
        if (choice == 1) {
            char name[50];
            printf("Enter voter name: ");
            scanf("%s", name);
            int index = find_voter(name);
            if (index == -1) {
                add_voter(name);
            } else {
                printf("%s is already registered.\n", name);
            }
        } else if (choice == 2) {
            char name[50];
            printf("Enter voter name: ");
            scanf("%s", name);
            int index = find_voter(name);
            if (index == -1) {
                printf("%s is not registered.\n", name);
            } else {
                int candidate_index;
                printf("Enter candidate index: ");
                scanf("%d", &candidate_index);
                if (candidate_index >= 0 && candidate_index < num_candidates) {
                    add_vote(candidate_index, 1);
                    printf("%s voted for %s.\n", voters[index].name, candidates[candidate_index].name);
                } else {
                    printf("Invalid candidate index.\n");
                }
            }
        } else if (choice == 3) {
            int i;
            for (i = 0; i < num_candidates; i++) {
                printf("%d. %s (%d votes)\n", i+1, candidates[i].name, candidates[i].votes);
            }
        } else if (choice == 4) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}