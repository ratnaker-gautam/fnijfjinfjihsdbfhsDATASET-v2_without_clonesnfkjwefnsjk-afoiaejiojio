//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define MAX_PLAYERS 4
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
  char name[MAX_WORD_LENGTH];
  int score;
  char words[MAX_WORDS][MAX_WORD_LENGTH];
} Player;

typedef struct {
  char word[MAX_WORD_LENGTH];
  int index;
} Word;

typedef struct {
  Player players[MAX_PLAYERS];
  Word words[MAX_WORDS];
  int num_players;
  int num_words;
} Game;

void init_game(Game *game) {
  game->num_players = 0;
  game->num_words = 0;
}

void add_player(Game *game, char *name) {
  if (game->num_players < MAX_PLAYERS) {
    strcpy(game->players[game->num_players].name, name);
    game->players[game->num_players].score = 0;
    game->num_players++;
  }
}

void add_word(Game *game, char *word) {
  if (game->num_words < MAX_WORDS) {
    strcpy(game->words[game->num_words].word, word);
    game->words[game->num_words].index = -1;
    game->num_words++;
  }
}

void check_words(Game *game) {
  for (int i = 0; i < game->num_words; i++) {
    for (int j = 0; j < game->num_players; j++) {
      for (int k = 0; k < game->num_words; k++) {
        if (strcmp(game->words[i].word, game->players[j].words[k]) == 0) {
          game->words[i].index = j;
          game->players[j].score++;
        }
      }
    }
  }
}

void print_results(Game *game) {
  printf("Results:\n");
  for (int i = 0; i < game->num_players; i++) {
    printf("%s: %d\n", game->players[i].name, game->players[i].score);
  }
}

int main() {
  Game game;
  init_game(&game);

  add_player(&game, "Player 1");
  add_player(&game, "Player 2");
  add_player(&game, "Player 3");
  add_player(&game, "Player 4");

  add_word(&game, "cat");
  add_word(&game, "dog");
  add_word(&game, "fish");
  add_word(&game, "bird");
  add_word(&game, "mouse");

  add_word(&game, "Player 1: cat");
  add_word(&game, "Player 2: dog");
  add_word(&game, "Player 3: fish");
  add_word(&game, "Player 4: bird");

  check_words(&game);

  print_results(&game);

  return 0;
}