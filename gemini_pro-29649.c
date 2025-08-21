//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define NUM_MONSTERS 10

typedef struct {
  int x;
  int y;
  int hp;
  int atk;
  int def;
} Monster;

typedef struct {
  int x;
  int y;
  int hp;
  int atk;
  int def;
} Player;

void generate_dungeon(char dungeon[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (i == 0 || i == ROWS - 1 || j == 0 || j == COLS - 1) {
        dungeon[i][j] = '#';
      } else {
        dungeon[i][j] = '.';
      }
    }
  }
}

void place_monsters(char dungeon[ROWS][COLS], Monster monsters[NUM_MONSTERS]) {
  for (int i = 0; i < NUM_MONSTERS; i++) {
    int x, y;
    do {
      x = rand() % (ROWS - 2) + 1;
      y = rand() % (COLS - 2) + 1;
    } while (dungeon[x][y] != '.');
    monsters[i].x = x;
    monsters[i].y = y;
    monsters[i].hp = 100;
    monsters[i].atk = 10;
    monsters[i].def = 5;
    dungeon[x][y] = 'M';
  }
}

void place_player(char dungeon[ROWS][COLS], Player *player) {
  int x, y;
  do {
    x = rand() % (ROWS - 2) + 1;
    y = rand() % (COLS - 2) + 1;
  } while (dungeon[x][y] != '.');
  player->x = x;
  player->y = y;
  player->hp = 100;
  player->atk = 10;
  player->def = 5;
  dungeon[x][y] = '@';
}

void print_dungeon(char dungeon[ROWS][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%c", dungeon[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  char dungeon[ROWS][COLS];
  generate_dungeon(dungeon);

  Monster monsters[NUM_MONSTERS];
  place_monsters(dungeon, monsters);

  Player player;
  place_player(dungeon, &player);

  print_dungeon(dungeon);

  while (1) {
    // Get player input
    char input;
    scanf(" %c", &input);

    // Move player
    switch (input) {
      case 'w':
        if (dungeon[player.x - 1][player.y] != '#') {
          dungeon[player.x][player.y] = '.';
          player.x--;
          dungeon[player.x][player.y] = '@';
        }
        break;
      case 's':
        if (dungeon[player.x + 1][player.y] != '#') {
          dungeon[player.x][player.y] = '.';
          player.x++;
          dungeon[player.x][player.y] = '@';
        }
        break;
      case 'a':
        if (dungeon[player.x][player.y - 1] != '#') {
          dungeon[player.x][player.y] = '.';
          player.y--;
          dungeon[player.x][player.y] = '@';
        }
        break;
      case 'd':
        if (dungeon[player.x][player.y + 1] != '#') {
          dungeon[player.x][player.y] = '.';
          player.y++;
          dungeon[player.x][player.y] = '@';
        }
        break;
    }

    // Check for monsters
    for (int i = 0; i < NUM_MONSTERS; i++) {
      if (player.x == monsters[i].x && player.y == monsters[i].y) {
        // Attack monster
        int damage = player.atk - monsters[i].def;
        if (damage < 0) {
          damage = 0;
        }
        monsters[i].hp -= damage;

        // Check if monster is dead
        if (monsters[i].hp <= 0) {
          dungeon[monsters[i].x][monsters[i].y] = '.';
        }

        // Attack player
        damage = monsters[i].atk - player.def;
        if (damage < 0) {
          damage = 0;
        }
        player.hp -= damage;

        // Check if player is dead
        if (player.hp <= 0) {
          printf("You died!\n");
          return 0;
        }
      }
    }

    // Print dungeon
    print_dungeon(dungeon);
  }

  return 0;
}