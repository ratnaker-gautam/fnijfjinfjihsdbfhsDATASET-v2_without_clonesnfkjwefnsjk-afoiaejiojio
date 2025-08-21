//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

int main() {
  int sockfd, newsockfd, port, clientlen;
  char buffer[1024], hostname[256];

  // Define port number
  port = 8080;

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind socket to port
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  while (1) {
    // Accept client connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Get client hostname
    gethostname(hostname, sizeof(hostname));

    // Send welcome message
    sprintf(buffer, "Welcome, %s!", hostname);
    send(newsockfd, buffer, strlen(buffer), 0);

    // Receive client message
    recv(newsockfd, buffer, 1024, 0);

    // Print client message
    printf("Client: %s said: %s\n", hostname, buffer);

    // Close client connection
    close(newsockfd);
  }

  return 0;
}