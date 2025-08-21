//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define SIZE 4 // We will have a 4x4 grid
#define TOTAL_CARDS (SIZE * SIZE)
#define MAX_TRIES 10

char cards[TOTAL_CARDS];
char revealed[TOTAL_CARDS];

void initialize() {
    char card_types[] = "AABBCCDD"; // The pairs of cards
    for (int i = 0; i < TOTAL_CARDS; i++) {
        revealed[i] = '*'; // Initially hide all cards
    }
    srand(time(NULL));
    
    // Shuffle the cards
    for (int i = 0; i < TOTAL_CARDS; i++) {
        int r = rand() % TOTAL_CARDS;
        char temp = card_types[i];
        card_types[i] = card_types[r];
        card_types[r] = temp;
    }
    
    memcpy(cards, card_types, sizeof(card_types));
}

void display() {
    printf("\nBoard:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", revealed[i * SIZE + j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool is_match(int first, int second) {
    return cards[first] == cards[second];
}

int get_user_input(const char *prompt) {
    int choice;
    printf("%s", prompt);
    while (1) {
        if (scanf("%d", &choice) != 1 || choice < 0 || choice >= TOTAL_CARDS) {
            printf("Invalid input! Please enter a valid card number (0-%d): ", TOTAL_CARDS - 1);
            while (getchar() != '\n'); // Clear invalid input
        } else {
            break;
        }
    }
    return choice;
}

void game_loop() {
    int tries = 0, pairs_found = 0;

    while (tries < MAX_TRIES && pairs_found < TOTAL_CARDS / 2) {
        display();
        printf("Try %d of %d\n", tries + 1, MAX_TRIES);

        int first_card = get_user_input("Choose your first card (0 to 15): ");
        revealed[first_card] = cards[first_card];

        display();

        int second_card = get_user_input("Choose your second card (0 to 15): ");
        revealed[second_card] = cards[second_card];

        display();

        if (is_match(first_card, second_card)) {
            printf("It's a match!\n");
            pairs_found++;
        } else {
            printf("Not a match. Try again!\n");
            revealed[first_card] = '*'; // hide first card
            revealed[second_card] = '*'; // hide second card
        }

        tries++;
    }

    if (pairs_found == TOTAL_CARDS / 2) {
        printf("Congratulations! You've found all pairs!\n");
    } else {
        printf("Game over! Better luck next time!\n");
    }
}

int main() {
    printf("🎉 Welcome to the Memory Game! 🎉\n");
    
    initialize();
    game_loop();

    printf("Thanks for playing! See you next time!\n");
    return 0;
}