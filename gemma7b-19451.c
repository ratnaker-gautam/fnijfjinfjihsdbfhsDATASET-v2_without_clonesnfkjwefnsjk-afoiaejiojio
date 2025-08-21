//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10

int main() {
  int sockfd, newsockfd, client_sockaddr_len, clients[MAX_CLIENTS], client_id = 0, msg_len, msg[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  bind(sockfd, NULL, 0);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&clients, &client_sockaddr_len);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    clients[client_id] = newsockfd;
    client_id++;

    printf("Client %d connected.\n", clients[client_id - 1]);

    while (1) {
      msg_len = read(clients[client_id - 1], msg, 1024);
      if (msg_len < 0) {
        perror("Error reading message");
        break;
      }

      printf("Client %d: %s\n", clients[client_id - 1], msg);

      msg_len = write(clients[client_id - 1], msg, msg_len);
      if (msg_len < 0) {
        perror("Error writing message");
        break;
      }

      if (strcmp(msg, "quit") == 0) {
        break;
      }
    }

    close(clients[client_id - 1]);
    clients[client_id - 1] = -1;
    printf("Client %d disconnected.\n", clients[client_id - 1]);
  }

  return 0;
}