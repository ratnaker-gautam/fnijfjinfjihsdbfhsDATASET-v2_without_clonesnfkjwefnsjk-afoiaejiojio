//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_Players 2

typedef struct Player {
  char name[20];
  int score;
  int position;
  char direction;
} Player;

void initializePlayers(Player *players, int numPlayers) {
  for (int i = 0; i < numPlayers; i++) {
    players[i].name[0] = '\0';
    players[i].score = 0;
    players[i].position = 0;
    players[i].direction = 'S';
  }
}

void handleInput(Player *players, int numPlayers) {
  for (int i = 0; i < numPlayers; i++) {
    printf("%s, enter your move (w/a/s/d): ", players[i].name);
    char move = getchar();

    switch (move) {
      case 'w':
        players[i].direction = 'N';
        break;
      case 'a':
        players[i].direction = 'W';
        break;
      case 's':
        players[i].direction = 'S';
        break;
      case 'd':
        players[i].direction = 'E';
        break;
      default:
        printf("Invalid move.\n");
    }
  }
}

void updatePositions(Player *players, int numPlayers) {
  for (int i = 0; i < numPlayers; i++) {
    switch (players[i].direction) {
      case 'N':
        players[i].position++;
        break;
      case 'W':
        players[i].position--;
        break;
      case 'S':
        players[i].position++;
        break;
      case 'E':
        players[i].position++;
        break;
    }
  }
}

void displayBoard(Player *players, int numPlayers) {
  for (int i = 0; i < numPlayers; i++) {
    printf("%s is at position %d.\n", players[i].name, players[i].position);
  }
}

int main() {
  Player players[MAX_Players];
  initializePlayers(players, MAX_Players);

  int numPlayers = 2;

  for (int round = 0; round < 10; round++) {
    handleInput(players, numPlayers);
    updatePositions(players, numPlayers);
    displayBoard(players, numPlayers);
  }

  return 0;
}