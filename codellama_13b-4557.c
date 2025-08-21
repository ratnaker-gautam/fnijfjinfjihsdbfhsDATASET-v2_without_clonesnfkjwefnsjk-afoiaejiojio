//Code Llama-13B DATASET v1.0 Category: Game ; Style: ephemeral
/* Ephemeral Game */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LEN 16
#define MAX_TRIES 5
#define MAX_GUESSES 6

typedef struct {
  char word[MAX_WORD_LEN];
  char guessed[MAX_WORD_LEN];
  int num_tries;
  int num_guesses;
} game_t;

void init_game(game_t* game) {
  game->num_tries = 0;
  game->num_guesses = 0;
  strcpy(game->word, "");
  strcpy(game->guessed, "");
}

bool is_word_guessed(game_t* game) {
  return strcmp(game->word, game->guessed) == 0;
}

bool is_game_over(game_t* game) {
  return game->num_tries >= MAX_TRIES || is_word_guessed(game);
}

void print_game(game_t* game) {
  printf("Word: ");
  for (int i = 0; i < strlen(game->word); i++) {
    if (game->guessed[i]) {
      printf("%c", game->word[i]);
    } else {
      printf("_");
    }
  }
  printf("\n");
  printf("Guessed: ");
  for (int i = 0; i < strlen(game->guessed); i++) {
    if (game->guessed[i]) {
      printf("%c", game->guessed[i]);
    } else {
      printf("_");
    }
  }
  printf("\n");
  printf("Tries left: %d\n", MAX_TRIES - game->num_tries);
  printf("Guesses left: %d\n", MAX_GUESSES - game->num_guesses);
}

void play_game(game_t* game) {
  srand(time(NULL));
  init_game(game);
  while (!is_game_over(game)) {
    char guess;
    printf("Enter a letter: ");
    scanf(" %c", &guess);
    if (strchr(game->word, guess) == NULL) {
      game->num_tries++;
      printf("Wrong guess\n");
      continue;
    }
    game->num_guesses++;
    strncat(game->guessed, &guess, 1);
    if (is_word_guessed(game)) {
      printf("You win!\n");
      break;
    }
  }
  if (game->num_tries >= MAX_TRIES) {
    printf("You lose! The word was %s\n", game->word);
  }
}

int main() {
  game_t game;
  play_game(&game);
  return 0;
}