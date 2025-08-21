//MISTRAL-7B DATASET v1.0 Category: Electronic Voting System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#define TABLE_SIZE 101

typedef struct {
    char name[32];
    int votes;
} Candidate;

unsigned long hash(char *str) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % TABLE_SIZE;
}

void add_vote(Candidate *table, char *name) {
    int index = hash(name) % TABLE_SIZE;

    if (table[index].votes > 0) {
        table[index].votes++;
    }
}

bool candidate_exists(Candidate *table, char *name) {
    int index = hash(name) % TABLE_SIZE;

    return table[index].votes > 0;
}

void print_winner(Candidate *table) {
    int max_votes = 0;
    int max_index = 0;

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].votes > max_votes) {
            max_votes = table[i].votes;
            max_index = i;
        }
    }

    printf("The winner is %s with %d votes.\n", table[max_index].name, table[max_index].votes);
}

int main() {
    Candidate candidates[TABLE_SIZE];
    char input[64];

    for (int i = 0; i < TABLE_SIZE; i++) {
        strcpy(candidates[i].name, "");
        candidates[i].votes = 0;
    }

    while (true) {
        printf("Enter a candidate name or 'quit' to exit: ");
        fgets(input, sizeof(input), stdin);

        input[strlen(input) - 1] = '\0';

        if (strcmp(input, "quit") == 0) {
            break;
        }

        for (int i = 0; i < TABLE_SIZE; i++) {
            if (strcmp(input, candidates[i].name) == 0 && candidates[i].votes > 0) {
                printf("You have already voted for %s. Please vote for a different candidate.\n", input);
                break;
            }
        }

        if (!candidate_exists(candidates, input)) {
            int index = hash(input) % TABLE_SIZE;

            strcpy(candidates[index].name, input);
            add_vote(candidates, input);
            printf("%s has been added to the voting system.\n", input);
        } else {
            printf("%s has already been added to the voting system. You may only vote once.\n", input);
        }
    }

    print_winner(candidates);

    return 0;
}