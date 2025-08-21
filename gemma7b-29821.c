//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
  int sockfd, newsockfd, clientfd[MAX_CLIENTS];
  char buffer[1024];
  int i, n, client_num = 0;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  listen(sockfd, MAX_CLIENTS);

  while (client_num < MAX_CLIENTS) {
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    clientfd[client_num] = newsockfd;
    client_num++;

    printf("Client %d connected.\n", client_num);

    // Send a welcome message to the client
    write(clientfd[client_num], "Welcome to the C Chat server!", 35);

    // Listen for client messages
    while (1) {
      n = read(clientfd[client_num], buffer, 1024);
      if (n > 0) {
        // Broadcast the message to other clients
        for (i = 0; i < client_num; i++) {
          if (clientfd[i] != clientfd[client_num]) {
            write(clientfd[i], buffer, n);
          }
        }
      } else if (n == 0) {
        // Client disconnected
        printf("Client %d disconnected.\n", client_num);
        close(clientfd[client_num]);
        client_num--;
        break;
      } else {
        perror("Error reading from client");
      }
    }
  }

  close(sockfd);
  return 0;
}