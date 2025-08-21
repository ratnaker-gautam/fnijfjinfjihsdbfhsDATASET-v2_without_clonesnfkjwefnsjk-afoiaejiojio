//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, client_addr;
  char buffer[1024];
  int n;

  // Bind the socket to the port
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for connections
  listen(sockfd, 10);

  // Accept a connection
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Receive data from the client
  n = recv(newsockfd, buffer, 1024, 0);
  if (n < 0) {
    perror("Error receiving data");
    exit(1);
  }

  // Send data back to the client
  n = send(newsockfd, buffer, n, 0);
  if (n < 0) {
    perror("Error sending data");
    exit(1);
  }

  // Close the connection
  close(newsockfd);

  return 0;
}