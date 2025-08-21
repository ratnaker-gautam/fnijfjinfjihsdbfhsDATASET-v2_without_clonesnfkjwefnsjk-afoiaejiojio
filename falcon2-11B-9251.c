//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int MAX_PLAYERS = 10;
  int playerCount = 0;
  int currentPlayers[MAX_PLAYERS];
  int players[MAX_PLAYERS];
  int deadPlayers[MAX_PLAYERS];
  int i;
  int randNum;

  for (i = 0; i < MAX_PLAYERS; i++) {
    currentPlayers[i] = 0;
  }

  while (playerCount < MAX_PLAYERS) {
    int playerId;

    playerId = rand() % MAX_PLAYERS;

    while (currentPlayers[playerId] == 1) {
      playerId = rand() % MAX_PLAYERS;
    }

    players[playerCount] = playerId;
    currentPlayers[playerId] = 1;
    playerCount++;

    if (playerCount == MAX_PLAYERS) {
      printf("The game has reached capacity! Maximum number of players reached.\n");
      return 0;
    }
  }

  printf("The game has started!\n");

  while (1) {
    int alivePlayers = 0;
    int deadPlayers = 0;

    for (i = 0; i < MAX_PLAYERS; i++) {
      if (currentPlayers[i] == 1) {
        alivePlayers++;
        deadPlayers = 0;
      } else {
        deadPlayers++;
      }

      if (deadPlayers == MAX_PLAYERS) {
        break;
      }
    }

    printf("Alive players: %d\n", alivePlayers);
    printf("Dead players: %d\n", deadPlayers);

    if (deadPlayers == MAX_PLAYERS || alivePlayers == 0) {
      printf("The game has ended!\n");
      return 0;
    }

    for (i = 0; i < MAX_PLAYERS; i++) {
      if (currentPlayers[i] == 1) {
        randNum = rand() % 100;
        if (randNum < 50) {
          deadPlayers++;
          currentPlayers[i] = 0;
        }
      }
    }
  }

  return 0;
}