//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: random
// Bingo Simulator

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BALL 90
#define NUM_CARD 5

// function to generate a random number between 1 and 90
int get_random_number() {
    return (rand() % NUM_BALL) + 1;
}

// function to check if a number is on the card
int check_card(int *card, int num) {
    for (int i = 0; i < NUM_CARD; i++) {
        if (card[i] == num) {
            return 1;
        }
    }
    return 0;
}

// function to print the card
void print_card(int *card) {
    for (int i = 0; i < NUM_CARD; i++) {
        printf("%d ", card[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    int card[NUM_CARD];
    for (int i = 0; i < NUM_CARD; i++) {
        card[i] = get_random_number();
    }

    print_card(card);

    int num;
    while (1) {
        num = get_random_number();
        if (check_card(card, num)) {
            printf("Bingo!\n");
            break;
        }
        printf("Number: %d\n", num);
    }

    return 0;
}