//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define a structure to hold a pair of cards
typedef struct {
    int value;
    int color;
} Card;

// Define a function to print the cards
void print_cards(Card* cards, int size) {
    for (int i = 0; i < size; i++) {
        printf("Value: %d, Color: %d\n", cards[i].value, cards[i].color);
    }
}

// Define a function to match the cards
int match_cards(Card* cards1, Card* cards2, int size) {
    int matches = 0;
    for (int i = 0; i < size; i++) {
        if (cards1[i].value == cards2[i].value && cards1[i].color == cards2[i].color) {
            matches++;
        }
    }
    return matches;
}

// Define a function to play the game
int play_memory_game(Card* cards1, Card* cards2, int size) {
    int matches = 0;
    for (int i = 0; i < size; i++) {
        if (cards1[i].value == cards2[i].value && cards1[i].color == cards2[i].color) {
            matches++;
        }
    }
    return matches;
}

int main() {
    // Generate two sets of cards
    Card cards1[10] = { {1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}, {7, 7}, {8, 8}, {9, 9}, {10, 10} };
    Card cards2[10] = { {1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}, {6, 6}, {7, 7}, {8, 8}, {9, 9}, {10, 10} };

    // Print the cards
    printf("Cards 1:\n");
    print_cards(cards1, 10);
    printf("Cards 2:\n");
    print_cards(cards2, 10);

    // Match the cards
    int matches = match_cards(cards1, cards2, 10);
    printf("Matches: %d\n", matches);

    // Play the game
    int game_score = play_memory_game(cards1, cards2, 10);
    printf("Game score: %d\n", game_score);

    return 0;
}