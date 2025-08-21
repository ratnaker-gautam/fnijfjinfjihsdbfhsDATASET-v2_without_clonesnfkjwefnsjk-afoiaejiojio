//Gemma-7B DATASET v1.0 Category: Chat server ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define MAX_MSG_LEN 256

struct client_info {
  char name[256];
  int sockfd;
  struct sockaddr_in addr;
};

int main() {
  int listenfd, sockfd, client_fd, i, j;
  struct client_info clients[MAX_CLIENTS];
  char msg[MAX_MSG_LEN];

  listenfd = socket(AF_INET, SOCK_STREAM, htons(65535));
  bind(listenfd, (struct sockaddr *)&clients[0].addr, sizeof(clients[0].addr));
  printf("Server is running on port 65535...\n");

  for (i = 0; i < MAX_CLIENTS; i++) {
    clients[i].sockfd = -1;
  }

  while (1) {
    client_fd = accept(listenfd, (struct sockaddr *)&clients[client_fd].addr, NULL);
    for (j = 0; j < MAX_CLIENTS; j++) {
      if (clients[j].sockfd == -1) {
        clients[j].sockfd = client_fd;
        break;
      }
    }

    printf("Client %s has connected.\n", clients[client_fd].name);

    while (1) {
      recv(client_fd, msg, MAX_MSG_LEN, 0);
      printf("Client: %s: %s\n", clients[client_fd].name, msg);

      if (strcmp(msg, "quit") == 0) {
        break;
      }
    }

    close(client_fd);
    printf("Client %s has disconnected.\n", clients[client_fd].name);

    clients[client_fd].sockfd = -1;
  }

  return 0;
}