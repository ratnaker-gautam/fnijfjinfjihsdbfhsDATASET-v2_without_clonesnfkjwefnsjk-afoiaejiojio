//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, pid, clientlen;
  struct sockaddr_in serv_addr, client_addr;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind socket to port
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  listen(sockfd, &clientlen);

  // Client connection loop
  while (1) {
    // Accept client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Create a new process for each client
    pid = fork();

    // If the process is successful, the parent continues to listen for clients
    if (pid == 0) {
      // Client communication
      char message[1024];
      recv(newsockfd, message, 1024, 0);
      printf("Client: %s\n", message);
      send(newsockfd, message, strlen(message) + 1, 0);
      close(newsockfd);
      exit(0);
    }

    close(newsockfd);
  }

  return 0;
}