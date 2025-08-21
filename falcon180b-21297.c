//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 100

typedef struct {
    char name[50];
    int votes;
} candidate_t;

typedef struct {
    int id;
    char name[50];
    int voted;
} voter_t;

candidate_t candidates[MAX_CANDIDATES];
voter_t voters[MAX_VOTERS];

void init_candidates() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        candidates[i].votes = 0;
        sprintf(candidates[i].name, "Candidate %d", i+1);
    }
}

void init_voters() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        voters[i].id = i+1;
        voters[i].voted = 0;
        sprintf(voters[i].name, "Voter %d", i+1);
    }
}

void print_candidates() {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        printf("%-20s %d votes\n", candidates[i].name, candidates[i].votes);
    }
}

void print_voters() {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        if (voters[i].voted) {
            printf("%-20s has voted\n", voters[i].name);
        } else {
            printf("%-20s has not voted\n", voters[i].name);
        }
    }
}

int main() {
    int i, j, choice, candidate_id;
    char name[50];

    srand(time(NULL));
    init_candidates();
    init_voters();

    while (1) {
        system("clear");
        printf("Electronic Voting System\n");
        printf("-------------------------\n");
        print_candidates();
        printf("\n");
        printf("Enter your voter ID: ");
        scanf("%d", &i);
        if (i < 1 || i > MAX_VOTERS) {
            printf("Invalid voter ID\n");
            continue;
        }
        voters[i-1].voted = 1;
        printf("Enter your name: ");
        scanf("%s", name);
        strcpy(voters[i-1].name, name);

        while (1) {
            printf("\n");
            print_candidates();
            printf("\n");
            printf("Enter the ID of the candidate you want to vote for: ");
            scanf("%d", &candidate_id);
            if (candidate_id < 1 || candidate_id > MAX_CANDIDATES) {
                printf("Invalid candidate ID\n");
            } else {
                candidates[candidate_id-1].votes++;
                break;
            }
        }

        printf("\nThank you for voting!\n");
        printf("-------------------------\n");
        system("sleep 2");
    }

    return 0;
}