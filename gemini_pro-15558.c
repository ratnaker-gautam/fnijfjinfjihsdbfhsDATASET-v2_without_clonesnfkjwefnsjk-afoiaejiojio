//GEMINI-pro DATASET v1.0 Category: Tower of Hanoi Problem ; Style: innovative
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOWERS 3
#define MAX_DISKS 10

typedef struct {
  int num_disks;
  int disks[MAX_DISKS];
} tower_t;

typedef struct {
  tower_t towers[MAX_TOWERS];
  int num_towers;
} game_t;

void print_game(const game_t *game) {
  for (int i = 0; i < game->num_towers; i++) {
    printf("Tower %d: ", i + 1);
    for (int j = 0; j < game->towers[i].num_disks; j++) {
      printf("%d ", game->towers[i].disks[j]);
    }
    printf("\n");
  }
}

bool is_valid_move(const game_t *game, int from_tower, int to_tower) {
  if (from_tower < 0 || from_tower >= game->num_towers) {
    return false;
  }
  if (to_tower < 0 || to_tower >= game->num_towers) {
    return false;
  }
  if (game->towers[from_tower].num_disks == 0) {
    return false;
  }
  if (game->towers[to_tower].num_disks > 0 &&
      game->towers[from_tower].disks[game->towers[from_tower].num_disks - 1] >
          game->towers[to_tower].disks[game->towers[to_tower].num_disks - 1]) {
    return false;
  }
  return true;
}

void move_disk(game_t *game, int from_tower, int to_tower) {
  if (!is_valid_move(game, from_tower, to_tower)) {
    return;
  }
  int disk = game->towers[from_tower].disks[game->towers[from_tower].num_disks - 1];
  game->towers[from_tower].num_disks--;
  game->towers[to_tower].disks[game->towers[to_tower].num_disks++] = disk;
}

bool is_solved(const game_t *game) {
  return game->towers[0].num_disks == 0 && game->towers[1].num_disks == 0 &&
         game->towers[2].num_disks == MAX_DISKS;
}

void solve_tower_of_hanoi(game_t *game) {
  if (is_solved(game)) {
    return;
  }
  for (int i = 0; i < game->num_towers; i++) {
    for (int j = 0; j < game->num_towers; j++) {
      if (i == j) {
        continue;
      }
      move_disk(game, i, j);
      solve_tower_of_hanoi(game);
      move_disk(game, j, i);
    }
  }
}

int main() {
  game_t game;
  game.num_towers = 3;
  game.towers[0].num_disks = MAX_DISKS;
  for (int i = 0; i < MAX_DISKS; i++) {
    game.towers[0].disks[i] = MAX_DISKS - i;
  }
  game.towers[1].num_disks = 0;
  game.towers[2].num_disks = 0;

  print_game(&game);
  solve_tower_of_hanoi(&game);
  print_game(&game);

  return 0;
}