//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: distributed
#include <stdio.h>
#include <netdb.h>
#include <stdlib.h>

#define MAX_CLIENTS 10

int main() {
  int sockfd, newsockfd, clients = 0, i;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(8080);
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  listen(sockfd, MAX_CLIENTS);

  while (clients < MAX_CLIENTS) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client");
      continue;
    }

    clients++;

    printf("Client %d connected\n", clients);

    // Send a welcome message to the client
    send(newsockfd, "Welcome to the server!", 23, 0);

    // Receive a message from the client
    recv(newsockfd, buffer, 1024, 0);

    // Print the client's message
    printf("Client %d says: %s\n", clients, buffer);

    // Close the client connection
    close(newsockfd);
  }

  return 0;
}