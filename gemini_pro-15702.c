//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

typedef struct {
  char name[256];
  int x;
  int y;
} Player;

typedef struct {
  int width;
  int height;
  char tiles[100][100];
  Player players[100];
  int numPlayers;
} World;

World world;

void initWorld() {
  world.width = 100;
  world.height = 100;
  for (int i = 0; i < world.width; i++) {
    for (int j = 0; j < world.height; j++) {
      world.tiles[i][j] = '.';
    }
  }
  world.numPlayers = 0;
}

void addPlayer(char *name, int x, int y) {
  strcpy(world.players[world.numPlayers].name, name);
  world.players[world.numPlayers].x = x;
  world.players[world.numPlayers].y = y;
  world.numPlayers++;
}

void movePlayer(char *name, int dx, int dy) {
  for (int i = 0; i < world.numPlayers; i++) {
    if (strcmp(world.players[i].name, name) == 0) {
      world.players[i].x += dx;
      world.players[i].y += dy;
      break;
    }
  }
}

void drawWorld() {
  for (int i = 0; i < world.width; i++) {
    for (int j = 0; j < world.height; j++) {
      printf("%c", world.tiles[i][j]);
    }
    printf("\n");
  }
}

void handleClient(int sockfd) {
  char buffer[256];
  int n;

  while (1) {
    memset(buffer, 0, sizeof(buffer));
    n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0) {
      printf("Client disconnected\n");
      close(sockfd);
      return;
    }

    char *command = strtok(buffer, " ");
    if (strcmp(command, "join") == 0) {
      char *name = strtok(NULL, " ");
      int x = atoi(strtok(NULL, " "));
      int y = atoi(strtok(NULL, " "));
      addPlayer(name, x, y);
    } else if (strcmp(command, "move") == 0) {
      char *name = strtok(NULL, " ");
      int dx = atoi(strtok(NULL, " "));
      int dy = atoi(strtok(NULL, " "));
      movePlayer(name, dx, dy);
    } else if (strcmp(command, "quit") == 0) {
      close(sockfd);
      return;
    }

    drawWorld();
  }
}

int main() {
  int sockfd, newsockfd, clilen;
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, 5);

  initWorld();

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      continue;
    }

    handleClient(newsockfd);
  }

  close(sockfd);

  return 0;
}