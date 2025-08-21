//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int num;
    int revealed;
} Card;

typedef struct {
    int matches;
    int turns;
} Game;

int main() {
    // Initialize game
    Game game;
    game.matches = 0;
    game.turns = 0;

    // Create 16 cards
    Card cards[16];
    for (int i = 0; i < 16; i++) {
        cards[i].num = rand() % 16;
        cards[i].revealed = 0;
    }

    // Shuffle cards
    srand(time(NULL));
    for (int i = 0; i < 16; i++) {
        int j = rand() % 16;
        int temp = cards[i].num;
        cards[i].num = cards[j].num;
        cards[j].num = temp;
    }

    // Display cards
    printf("Initial cards: ");
    for (int i = 0; i < 16; i++) {
        printf("%d ", cards[i].num);
    }
    printf("\n");

    // Start game
    while (game.matches < 4 && game.turns < 100) {
        int turn = game.turns++;
        printf("Turn %d\n", turn);

        // Select two cards
        int card1 = rand() % 16;
        int card2 = rand() % 16;
        while (cards[card1].revealed || cards[card2].revealed) {
            card1 = rand() % 16;
            card2 = rand() % 16;
        }
        printf("Turn: %d, Selected Cards: %d, %d\n", turn, card1, card2);

        // Flip cards
        cards[card1].revealed = 1;
        cards[card2].revealed = 1;

        // Check matches
        if (cards[card1].num == cards[card2].num) {
            game.matches++;
            printf("Match! %d = %d\n", card1, card2);
        } else {
            printf("No match\n");
        }
    }

    // Display final score
    printf("Final score: %d matches in %d turns\n", game.matches, game.turns);

    return 0;
}