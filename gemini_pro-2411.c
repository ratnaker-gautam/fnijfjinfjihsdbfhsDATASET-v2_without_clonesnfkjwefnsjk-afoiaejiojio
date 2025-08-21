//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <string.h>

#define MAX_PLAYERS 100
#define MAX_TIME_TRAVELS 1000
#define PORT 5555

typedef struct player {
  char name[20];
  int time;
  int x;
  int y;
} player;

player players[MAX_PLAYERS];
int playerCount;

int main() {
  // Initialize the server
  int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in serverAddress;
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_addr.s_addr = INADDR_ANY;
  serverAddress.sin_port = htons(PORT);
  bind(serverSocket, (struct sockaddr *) &serverAddress, sizeof(serverAddress));
  listen(serverSocket, MAX_PLAYERS);

  // Accept connections from clients
  int clientSockets[MAX_PLAYERS];
  for (int i = 0; i < MAX_PLAYERS; i++) {
    clientSockets[i] = accept(serverSocket, NULL, NULL);
  }

  // Start the game
  while (1) {
    // Update the game state
    for (int i = 0; i < MAX_PLAYERS; i++) {
      // Get the player's input
      char input[100];
      recv(clientSockets[i], input, sizeof(input), 0);

      // Parse the input
      char *command = strtok(input, " ");
      if (strcmp(command, "move") == 0) {
        // Move the player
        int x = atoi(strtok(NULL, " "));
        int y = atoi(strtok(NULL, " "));
        players[i].x = x;
        players[i].y = y;
      } else if (strcmp(command, "timetravel") == 0) {
        // Time travel the player
        int time = atoi(strtok(NULL, " "));
        players[i].time = time;
      }
    }

    // Send the game state to the clients
    for (int i = 0; i < MAX_PLAYERS; i++) {
      char output[100];
      sprintf(output, "%s %d %d %d", players[i].name, players[i].time, players[i].x, players[i].y);
      send(clientSockets[i], output, sizeof(output), 0);
    }
  }

  // Close the server
  close(serverSocket);
  for (int i = 0; i < MAX_PLAYERS; i++) {
    close(clientSockets[i]);
  }

  return 0;
}