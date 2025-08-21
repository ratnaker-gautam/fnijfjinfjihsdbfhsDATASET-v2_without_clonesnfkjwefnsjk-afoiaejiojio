//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_EXITS 4

struct room {
  int exits[MAX_EXITS];
  int num_exits;
  char *description;
};

struct player {
  int room;
  int health;
};

struct monster {
  int room;
  int health;
};

struct game {
  struct room rooms[MAX_ROOMS];
  struct player player;
  struct monster monster;
};

// Function prototypes
void init_game(struct game *game);
void print_room(struct game *game);
void move_player(struct game *game, int direction);
void attack_monster(struct game *game);
int check_game_over(struct game *game);

int main() {
  struct game game;

  init_game(&game);

  while (!check_game_over(&game)) {
    print_room(&game);

    char input[10];
    printf("Enter a direction (n, s, e, w): ");
    scanf("%s", input);

    int direction;
    if (strcmp(input, "n") == 0) {
      direction = 0;
    } else if (strcmp(input, "s") == 0) {
      direction = 1;
    } else if (strcmp(input, "e") == 0) {
      direction = 2;
    } else if (strcmp(input, "w") == 0) {
      direction = 3;
    } else {
      printf("Invalid direction.\n");
      continue;
    }

    move_player(&game, direction);

    if (game.player.room == game.monster.room) {
      attack_monster(&game);
    }
  }

  if (game.player.health <= 0) {
    printf("You died! Game over.\n");
  } else {
    printf("You won! Congratulations.\n");
  }

  return 0;
}

void init_game(struct game *game) {
  // Initialize the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    game->rooms[i].num_exits = rand() % MAX_EXITS;
    for (int j = 0; j < game->rooms[i].num_exits; j++) {
      game->rooms[i].exits[j] = rand() % MAX_ROOMS;
    }
    game->rooms[i].description = malloc(100);
    sprintf(game->rooms[i].description, "Room %d", i);
  }

  // Initialize the player
  game->player.room = 0;
  game->player.health = 100;

  // Initialize the monster
  game->monster.room = rand() % MAX_ROOMS;
  game->monster.health = 100;
}

void print_room(struct game *game) {
  printf("You are in room %d.\n", game->player.room);
  printf("%s\n", game->rooms[game->player.room].description);
  printf("Exits:");
  for (int i = 0; i < game->rooms[game->player.room].num_exits; i++) {
    printf(" %d", game->rooms[game->player.room].exits[i]);
  }
  printf("\n");
}

void move_player(struct game *game, int direction) {
  if (direction < 0 || direction >= game->rooms[game->player.room].num_exits) {
    printf("Invalid direction.\n");
    return;
  }

  game->player.room = game->rooms[game->player.room].exits[direction];
}

void attack_monster(struct game *game) {
  printf("You attack the monster!\n");

  int damage = rand() % 20;
  game->monster.health -= damage;

  printf("You deal %d damage to the monster.\n", damage);

  if (game->monster.health <= 0) {
    printf("You killed the monster!\n");
  } else {
    printf("The monster attacks you!\n");

    damage = rand() % 20;
    game->player.health -= damage;

    printf("The monster deals %d damage to you.\n", damage);
  }
}

int check_game_over(struct game *game) {
  if (game->player.health <= 0) {
    return 1;
  }

  if (game->monster.health <= 0) {
    return 1;
  }

  return 0;
}