//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd, clientfd;
  struct sockaddr_in clientSockAddr, serverSockAddr;
  char buffer[MAX_BUFFER_SIZE];

  // Bind socket to port 8080
  sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
  if (sockfd < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for connections
  listen(sockfd, 10);

  // Accept connection from client
  newsockfd = accept(sockfd, (struct sockaddr *)&clientSockAddr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Create a new socket for the client
  clientfd = socket(AF_INET, SOCK_STREAM, htons(8080));
  if (clientfd < 0) {
    perror("Error creating client socket");
    exit(1);
  }

  // Connect client socket to the server
  if (connect(clientfd, (struct sockaddr *)&serverSockAddr, sizeof(serverSockAddr)) < 0) {
    perror("Error connecting client socket");
    exit(1);
  }

  // Transfer data between client and server
  while (1) {
    // Read data from client
    int numBytesRead = read(newsockfd, buffer, MAX_BUFFER_SIZE);
    if (numBytesRead < 0) {
      perror("Error reading data");
      exit(1);
    }

    // If client has sent an end-of-file signal, break out of the loop
    if (numBytesRead == 0) {
      break;
    }

    // Write data to server
    int numBytesWritten = write(clientfd, buffer, numBytesRead);
    if (numBytesWritten < 0) {
      perror("Error writing data");
      exit(1);
    }
  }

  // Close sockets
  close(clientfd);
  close(newsockfd);
  close(sockfd);

  return 0;
}