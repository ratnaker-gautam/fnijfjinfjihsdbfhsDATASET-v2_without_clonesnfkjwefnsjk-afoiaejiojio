//Gemma-7B DATASET v1.0 Category: Electronic Voting System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define NUM_CANDIDATES 3
#define NUM_VOTES 50

typedef struct Voter {
    char name[255];
    int vote_choice;
} Voter;

int main() {
    Voter voters[NUM_VOTES];
    char vote_record[NUM_CANDIDATES];

    // Initialize voters and vote record
    for (int i = 0; i < NUM_VOTES; i++) {
        voters[i].vote_choice = -1;
    }
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        vote_record[i] = 0;
    }

    // Simulate voting
    for (int i = 0; i < NUM_VOTES; i++) {
        printf("Voter %d, enter your name: ", i + 1);
        scanf("%s", voters[i].name);

        printf("Voter %d, select your candidate: ", i + 1);
        for (int j = 0; j < NUM_CANDIDATES; j++) {
            printf("%d. %s\n", j + 1, vote_record[j]);
        }
        scanf("%d", &voters[i].vote_choice);

        // Validate vote
        if (voters[i].vote_choice < 1 || voters[i].vote_choice > NUM_CANDIDATES) {
            printf("Invalid vote.\n");
            continue;
        }

        // Record vote
        vote_record[voters[i].vote_choice - 1]++;
    }

    // Print results
    printf("Election Results:\n");
    for (int i = 0; i < NUM_CANDIDATES; i++) {
        printf("%s: %d votes\n", vote_record[i], vote_record[i]);
    }

    return 0;
}