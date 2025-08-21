//GEMINI-pro DATASET v1.0 Category: Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_PLAYERS 4
#define BOARD_SIZE 10

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  char name[32];
  Position position;
  int score;
} Player;

typedef struct {
  Player players[MAX_PLAYERS];
  int num_players;
  char board[BOARD_SIZE][BOARD_SIZE];
  sem_t mutex;
} Game;

Game game;

void init_game() {
  memset(&game, 0, sizeof(Game));
  sem_init(&game.mutex, 0, 1);

  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      game.board[i][j] = '.';
    }
  }
}

void join_game(char *name) {
  sem_wait(&game.mutex);

  if (game.num_players < MAX_PLAYERS) {
    strcpy(game.players[game.num_players].name, name);
    game.players[game.num_players].position.x = rand() % BOARD_SIZE;
    game.players[game.num_players].position.y = rand() % BOARD_SIZE;
    game.num_players++;
  }

  sem_post(&game.mutex);
}

void update_position(char *name, int x, int y) {
  sem_wait(&game.mutex);

  for (int i = 0; i < game.num_players; i++) {
    if (strcmp(game.players[i].name, name) == 0) {
      game.players[i].position.x = x;
      game.players[i].position.y = y;
      break;
    }
  }

  sem_post(&game.mutex);
}

void draw_board() {
  sem_wait(&game.mutex);

  printf("\n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      char c = game.board[i][j];
      for (int k = 0; k < game.num_players; k++) {
        if (game.players[k].position.x == i && game.players[k].position.y == j) {
          c = game.players[k].name[0];
          break;
        }
      }
      printf("%c ", c);
    }
    printf("\n");
  }

  sem_post(&game.mutex);
}

void *player_thread(void *arg) {
  char *name = (char *)arg;

  while (1) {
    // Get player input
    char input[32];
    printf("%s> ", name);
    scanf("%s", input);

    // Parse input
    if (strcmp(input, "up") == 0) {
      update_position(name, game.players[0].position.x - 1, game.players[0].position.y);
    } else if (strcmp(input, "down") == 0) {
      update_position(name, game.players[0].position.x + 1, game.players[0].position.y);
    } else if (strcmp(input, "left") == 0) {
      update_position(name, game.players[0].position.x, game.players[0].position.y - 1);
    } else if (strcmp(input, "right") == 0) {
      update_position(name, game.players[0].position.x, game.players[0].position.y + 1);
    } else if (strcmp(input, "quit") == 0) {
      break;
    }

    // Draw the board
    draw_board();
  }

  return NULL;
}

int main() {
  init_game();

  // Create player threads
  pthread_t threads[MAX_PLAYERS];
  for (int i = 0; i < MAX_PLAYERS; i++) {
    char name[32];
    printf("Enter player %d name: ", i + 1);
    scanf("%s", name);
    pthread_create(&threads[i], NULL, player_thread, (void *)name);
  }

  // Join player threads
  for (int i = 0; i < MAX_PLAYERS; i++) {
    pthread_join(threads[i], NULL);
  }

  return 0;
}