//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESSES 10
#define MIN_GUESS 1
#define MAX_VALUE 100

struct guess {
    int value;
    int correct;
};

struct game {
    int hidden_value;
    struct guess guesses[MAX_GUESSES];
    int current_guess;
};

void init_game(struct game *game) {
    game->hidden_value = (int)(rand() % MAX_VALUE) + 1;
    for (int i = 0; i < MAX_GUESSES; i++) {
        game->guesses[i].value = 0;
        game->guesses[i].correct = 0;
    }
    game->current_guess = 0;
}

void print_game(struct game *game) {
    printf("Welcome to C Table! \n");
    printf("Your current guess is %d\n", game->guesses[game->current_guess].value);
    printf("The hidden value is %d\n", game->hidden_value);
}

void handle_guess(struct game *game, int guess) {
    if (guess > MAX_VALUE || guess < MIN_GUESS) {
        printf("Out of bounds! Try again.\n");
        return;
    }
    if (guess == game->hidden_value) {
        printf("Correct! You win! \n");
        return;
    }
    game->guesses[game->current_guess].value = guess;
    game->guesses[game->current_guess].correct = 0;
    if (guess > game->hidden_value) {
        game->current_guess++;
    } else {
        game->current_guess--;
    }
    if (game->current_guess >= MAX_GUESSES) {
        game->current_guess = MAX_GUESSES - 1;
    }
    if (game->current_guess < 0) {
        game->current_guess = 0;
    }
}

int main() {
    struct game game;
    init_game(&game);
    print_game(&game);
    for (int i = 0; i < MAX_GUESSES; i++) {
        int guess = getchar();
        handle_guess(&game, guess);
    }
    print_game(&game);
    return 0;
}