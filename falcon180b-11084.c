//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CANDIDATES 10
#define MAX_VOTERS 1000

struct candidate {
    char name[50];
    int votes;
};

struct voter {
    int id;
    char name[50];
};

void generate_candidates(struct candidate candidates[MAX_CANDIDATES]) {
    int i;
    for (i = 0; i < MAX_CANDIDATES; i++) {
        sprintf(candidates[i].name, "Candidate %d", i + 1);
        candidates[i].votes = 0;
    }
}

void generate_voters(struct voter voters[MAX_VOTERS]) {
    int i;
    for (i = 0; i < MAX_VOTERS; i++) {
        sprintf(voters[i].name, "Voter %d", i + 1);
        voters[i].id = i + 1;
    }
}

int main() {
    struct candidate candidates[MAX_CANDIDATES];
    struct voter voters[MAX_VOTERS];
    int num_candidates, num_voters, i, j, choice;
    time_t start_time, end_time;

    srand(time(NULL));
    generate_candidates(candidates);
    generate_voters(voters);

    printf("Enter number of candidates: ");
    scanf("%d", &num_candidates);
    printf("Enter number of voters: ");
    scanf("%d", &num_voters);

    if (num_candidates > MAX_CANDIDATES || num_voters > MAX_VOTERS) {
        printf("Invalid number of candidates or voters.\n");
        return 1;
    }

    start_time = time(NULL);
    for (i = 0; i < num_voters; i++) {
        printf("Voter %d is voting...\n", voters[i].id);
        for (j = 0; j < num_candidates; j++) {
            printf("Candidate %s: ", candidates[j].name);
        }
        printf("Enter your choice: ");
        scanf("%d", &choice);
        if (choice >= 1 && choice <= num_candidates) {
            candidates[choice - 1].votes++;
        } else {
            printf("Invalid choice.\n");
        }
    }
    end_time = time(NULL);

    printf("\nElection results:\n");
    for (i = 0; i < num_candidates; i++) {
        printf("%s: %d votes\n", candidates[i].name, candidates[i].votes);
    }

    printf("\nTotal voters: %d\n", num_voters);
    printf("Total time taken: %ld seconds\n", end_time - start_time);

    return 0;
}