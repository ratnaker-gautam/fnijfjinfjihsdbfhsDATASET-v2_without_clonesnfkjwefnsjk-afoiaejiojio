//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int number;
    int marked;
} Cell;

typedef struct {
    Cell cells[25];
} Card;

typedef struct {
    Card cards[4];
    int called_numbers[75];
    int called_numbers_count;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < 75; i++) {
        game->called_numbers[i] = 0;
    }
    game->called_numbers_count = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 25; j++) {
            game->cards[i].cells[j].number = (i + 1) * 100 + j + 1;
            game->cards[i].cells[j].marked = 0;
        }
    }
}

void print_card(Card *card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->cells[i * 5 + j].marked) {
                printf("X ");
            } else {
                printf("%2d ", card->cells[i * 5 + j].number);
            }
        }
        printf("\n");
    }
}

void print_cards(Game *game) {
    for (int i = 0; i < 4; i++) {
        printf("Card %d:\n", i + 1);
        print_card(&game->cards[i]);
        printf("\n");
    }
}

int call_number(Game *game) {
    int number = rand() % 75 + 1;
    while (game->called_numbers[number - 1]) {
        number = rand() % 75 + 1;
    }
    game->called_numbers[number - 1] = 1;
    game->called_numbers_count++;
    return number;
}

int check_card(Card *card) {
    // Check rows
    for (int i = 0; i < 5; i++) {
        int row_marked = 1;
        for (int j = 0; j < 5; j++) {
            row_marked &= card->cells[i * 5 + j].marked;
        }
        if (row_marked) {
            return 1;
        }
    }

    // Check columns
    for (int i = 0; i < 5; i++) {
        int column_marked = 1;
        for (int j = 0; j < 5; j++) {
            column_marked &= card->cells[j * 5 + i].marked;
        }
        if (column_marked) {
            return 1;
        }
    }

    // Check diagonals
    int diagonal1_marked = 1;
    int diagonal2_marked = 1;
    for (int i = 0; i < 5; i++) {
        diagonal1_marked &= card->cells[i * 5 + i].marked;
        diagonal2_marked &= card->cells[i * 5 + 4 - i].marked;
    }
    if (diagonal1_marked || diagonal2_marked) {
        return 1;
    }

    return 0;
}

int check_cards(Game *game) {
    for (int i = 0; i < 4; i++) {
        if (check_card(&game->cards[i])) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    Game game;
    init_game(&game);

    // Print the initial cards
    print_cards(&game);

    // Call numbers until a winner is found
    int winner = 0;
    while (!winner) {
        int number = call_number(&game);
        printf("Called number: %d\n", number);

        // Mark the number on the cards
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 25; j++) {
                if (game.cards[i].cells[j].number == number) {
                    game.cards[i].cells[j].marked = 1;
                }
            }
        }

        // Print the updated cards
        print_cards(&game);

        // Check if there is a winner
        winner = check_cards(&game);
    }

    printf("Winner!\n");

    return 0;
}