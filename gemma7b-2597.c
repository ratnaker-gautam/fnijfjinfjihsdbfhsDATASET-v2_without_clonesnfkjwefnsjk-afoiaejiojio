//Gemma-7B DATASET v1.0 Category: Chat server ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
  int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, n;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Listen for connections
  listen(sockfd, MAX_CLIENTS);

  // Accept connections
  for (i = 0; i < MAX_CLIENTS; i++) {
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Send a welcome message
    write(newsockfd, "Welcome to the C Chat server!", 34);

    // Receive a message
    n = read(newsockfd, buffer, 1024);
    if (n < 0) {
      perror("Error receiving message");
      close(newsockfd);
      continue;
    }

    // Broadcast the message to all clients
    for (int j = 0; j < MAX_CLIENTS; j++) {
      if (clientfd[j] != newsockfd) {
        write(clientfd[j], buffer, n);
      }
    }

    // Close the connection
    close(newsockfd);
  }

  return 0;
}