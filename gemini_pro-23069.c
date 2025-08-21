//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 10

typedef struct {
  char name[20];
  int x, y;
  int speed;
  int direction;
} Player;

Player players[MAX_PLAYERS];
int num_players = 0;

void add_player(char *name, int x, int y, int speed, int direction) {
  strcpy(players[num_players].name, name);
  players[num_players].x = x;
  players[num_players].y = y;
  players[num_players].speed = speed;
  players[num_players].direction = direction;
  num_players++;
}

void update_players() {
  for (int i = 0; i < num_players; i++) {
    players[i].x += players[i].speed * cos(players[i].direction);
    players[i].y += players[i].speed * sin(players[i].direction);
  }
}

void draw_players() {
  for (int i = 0; i < num_players; i++) {
    printf("%s: (%d, %d)\n", players[i].name, players[i].x, players[i].y);
  }
}

int main() {
  srand(time(NULL));

  // Add some players
  add_player("Player 1", 0, 0, 1, 0);
  add_player("Player 2", 100, 100, 2, 45);
  add_player("Player 3", 200, 200, 3, 90);
  add_player("Player 4", 300, 300, 4, 135);
  add_player("Player 5", 400, 400, 5, 180);

  // Update the players' positions
  for (int i = 0; i < 100; i++) {
    update_players();
  }

  // Draw the players
  draw_players();

  return 0;
}