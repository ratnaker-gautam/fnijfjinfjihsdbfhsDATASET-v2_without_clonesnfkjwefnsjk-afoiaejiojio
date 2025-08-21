//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 10
#define MAP_SIZE 1000

typedef struct {
  int x;
  int y;
} point;

typedef struct {
  point location;
  int speed;
  int direction;
} player;

player players[MAX_PLAYERS];
int num_players = 0;

void init_players() {
  for (int i = 0; i < MAX_PLAYERS; i++) {
    players[i].location.x = rand() % MAP_SIZE;
    players[i].location.y = rand() % MAP_SIZE;
    players[i].speed = rand() % 10 + 1;
    players[i].direction = rand() % 360;
  }
}

void move_players() {
  for (int i = 0; i < MAX_PLAYERS; i++) {
    players[i].location.x += players[i].speed * cos(players[i].direction * M_PI / 180);
    players[i].location.y += players[i].speed * sin(players[i].direction * M_PI / 180);
  }
}

void draw_map() {
  for (int i = 0; i < MAX_PLAYERS; i++) {
    printf("Player %d: (%d, %d)\n", i, players[i].location.x, players[i].location.y);
  }
}

int main() {
  srand(time(NULL));
  init_players();
  while (1) {
    move_players();
    draw_map();
    sleep(1);
  }
}