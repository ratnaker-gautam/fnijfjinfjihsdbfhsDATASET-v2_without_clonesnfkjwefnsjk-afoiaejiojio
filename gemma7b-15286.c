//Gemma-7B DATASET v1.0 Category: Networking ; Style: unmistakable
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define SERVER_PORT 8080

int main() {
  int sockfd, newsockfd, port, clilen, n;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Listen for connections
  listen(sockfd, &clilen);

  // Accept a connection
  newsockfd = accept(sockfd, NULL, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    return 1;
  }

  // Receive data
  n = recv(newsockfd, buffer, 1024, 0);
  if (n < 0) {
    perror("Error receiving data");
    return 1;
  }

  // Print data
  printf("Received: %s\n", buffer);

  // Send data
  n = send(newsockfd, buffer, n, 0);
  if (n < 0) {
    perror("Error sending data");
    return 1;
  }

  // Close connections
  close(newsockfd);
  close(sockfd);

  return 0;
}