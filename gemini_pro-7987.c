//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 5555
#define MAX_CLIENTS 10

struct client {
  int sockfd;
  int state; // 0: red, 1: yellow, 2: green
};

int main() {
  int sockfd, newsockfd, portno;
  socklen_t clilen;
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  portno = PORT;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, MAX_CLIENTS);

  struct client clients[MAX_CLIENTS];
  for (int i = 0; i < MAX_CLIENTS; i++) {
    clients[i].sockfd = -1;
    clients[i].state = 0;
  }

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      continue;
    }

    int empty_slot = -1;
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (clients[i].sockfd == -1) {
        empty_slot = i;
        break;
      }
    }

    if (empty_slot == -1) {
      send(newsockfd, "Server is full", 13, 0);
      close(newsockfd);
      continue;
    }

    clients[empty_slot].sockfd = newsockfd;
    clients[empty_slot].state = 0;

    printf("New client connected: %s\n", inet_ntoa(cli_addr.sin_addr));
  }

  close(sockfd);
  return 0;
}