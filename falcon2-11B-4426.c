//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_PAIRS 10

typedef struct {
    int value;
    int index;
} Pair;

Pair pairs[NUM_PAIRS];

void shuffle(Pair *pairs, int n) {
    int i, j;
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        Pair temp = pairs[i];
        pairs[i] = pairs[j];
        pairs[j] = temp;
    }
}

void display_pairs(Pair *pairs, int n) {
    int i;
    printf("Pairs: \n");
    for (i = 0; i < n; i++) {
        printf("Pair %d: %d -> %d\n", i, pairs[i].value, pairs[i].index);
    }
}

int main() {
    int i, j;

    for (i = 0; i < NUM_PAIRS; i++) {
        pairs[i].value = rand() % 100;
        pairs[i].index = rand() % (NUM_PAIRS + 1);
    }

    shuffle(pairs, NUM_PAIRS);

    printf("Memory Game\n");
    display_pairs(pairs, NUM_PAIRS);

    for (i = 0; i < NUM_PAIRS; i++) {
        for (j = 0; j < NUM_PAIRS; j++) {
            if (pairs[i].value == pairs[j].value) {
                if (pairs[i].index == pairs[j].index) {
                    printf("Congratulations! You found a pair.\n");
                } else {
                    printf("Sorry, that's not a match.\n");
                }
            }
        }
    }

    return 0;
}