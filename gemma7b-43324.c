//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_ADDR "127.0.0.1"

int main() {
  int sockfd, newsockfd, clientlen;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  if (bind(sockfd, (struct sockaddr *)NULL, 0) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  while (1) {
    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Receive data from the client
    clientlen = recv(newsockfd, buffer, 1024, 0);
    if (clientlen > 0) {
      // Print the data received from the client
      printf("Received: %s\n", buffer);

      // Send data back to the client
      send(newsockfd, buffer, clientlen, 0);
    }

    // Close the client connection
    close(newsockfd);
  }

  return 0;
}