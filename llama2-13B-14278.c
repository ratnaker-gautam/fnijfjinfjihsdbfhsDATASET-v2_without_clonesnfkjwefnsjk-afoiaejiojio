//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 20
#define MAX_GUESS 5

struct guess {
    char letter;
    int count;
};

struct game {
    char word[MAX_LENGTH];
    int length;
    struct guess guesses[MAX_GUESS];
    int guesses_left;
};

void init_game(struct game *game) {
    int i;

    game->length = rand() % 10 + 1;
    game->guesses_left = MAX_GUESS;

    for (i = 0; i < game->length; i++) {
        game->word[i] = 'a' + (rand() % 26);
    }

    for (i = 0; i < MAX_GUESS; i++) {
        game->guesses[i].letter = 'a' + (rand() % 26);
        game->guesses[i].count = 0;
    }
}

void print_game(struct game *game) {
    int i;

    printf("Welcome to Hangman Game!\n");
    printf("Guess the word:\n");

    for (i = 0; i < game->length; i++) {
        printf("%c ", game->word[i]);
    }

    printf("\nGuesses left: %d\n", game->guesses_left);
}

void update_guesses(struct game *game, char guess) {
    int i;

    for (i = 0; i < game->guesses_left; i++) {
        if (game->guesses[i].letter == guess) {
            game->guesses[i].count++;
            break;
        }
    }

    if (game->guesses_left == 0) {
        printf("You lost! The word was %s\n", game->word);
        return;
    }
}

void draw_game(struct game *game) {
    int i;

    for (i = 0; i < game->length; i++) {
        if (game->word[i] == ' ' && game->guesses_left > 0) {
            printf(" _______ ");
        } else if (game->word[i] == game->guesses[0].letter) {
            printf(" %c ", game->word[i]);
        } else {
            printf(" %c______ ", game->word[i]);
        }
    }

    printf("\nGuesses left: %d\n", game->guesses_left);
}

int main() {
    struct game game;

    init_game(&game);

    while (1) {
        char guess = getchar();

        update_guesses(&game, guess);

        draw_game(&game);

        if (game.guesses_left == 0) {
            break;
        }
    }

    return 0;
}