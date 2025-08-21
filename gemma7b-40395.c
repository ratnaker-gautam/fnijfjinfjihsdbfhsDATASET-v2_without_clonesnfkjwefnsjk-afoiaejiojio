//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
  int sockfd, newsockfd, client_fd[MAX_CLIENTS];
  struct sockaddr_in server_addr, client_addr;
  int server_port = 8080, clients = 0;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind server to port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(server_port);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  listen(sockfd, MAX_CLIENTS);

  // Client connection loop
  while (clients < MAX_CLIENTS) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client");
      continue;
    }

    client_fd[clients] = newsockfd;
    clients++;

    // Client communication
    char message[256];
    recv(client_fd[clients - 1], message, 256, 0);
    printf("Client %d: %s\n", clients - 1, message);

    send(client_fd[clients - 1], message, strlen(message) + 1, 0);

    // Close client connection
    close(client_fd[clients - 1]);
  }

  // Close server socket
  close(sockfd);

  return 0;
}