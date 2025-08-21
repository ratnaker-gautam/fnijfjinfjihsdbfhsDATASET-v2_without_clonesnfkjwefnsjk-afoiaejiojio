//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_PLAYERS 2

typedef struct {
  char name[32];
  int score;
} player_t;

int main() {
  int sockfd, newsockfd, n;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  char buffer[256];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, MAX_PLAYERS);

  clilen = sizeof(cli_addr);

  player_t players[MAX_PLAYERS];

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      continue;
    }

    bzero(buffer, 256);
    n = read(newsockfd, buffer, 255);
    if (n < 0) {
      perror("ERROR reading from socket");
      close(newsockfd);
      continue;
    }

    char *name = strtok(buffer, ",");
    char *score = strtok(NULL, ",");

    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
      if (!strcmp(players[i].name, name)) {
        players[i].score += atoi(score);
        break;
      }
    }

    if (i == MAX_PLAYERS) {
      strcpy(players[i].name, name);
      players[i].score = atoi(score);
    }

    bzero(buffer, 256);
    for (i = 0; i < MAX_PLAYERS; i++) {
      sprintf(buffer, "%s,%d;", players[i].name, players[i].score);
    }

    n = write(newsockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("ERROR writing to socket");
      close(newsockfd);
      continue;
    }

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}