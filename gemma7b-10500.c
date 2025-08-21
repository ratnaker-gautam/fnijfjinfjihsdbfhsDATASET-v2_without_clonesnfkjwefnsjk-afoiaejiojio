//Gemma-7B DATASET v1.0 Category: Networking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_BUFFER_SIZE];
  int n, port = 8080;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  listen(sockfd, 10);

  // Accept a client connection
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting client connection");
    exit(1);
  }

  // Read and write data
  n = read(newsockfd, buffer, MAX_BUFFER_SIZE);
  if (n > 0) {
    printf("Client: %s\n", buffer);
  }

  n = write(newsockfd, buffer, MAX_BUFFER_SIZE);
  if (n > 0) {
    printf("Server: %s\n", buffer);
  }

  // Close the connection
  close(newsockfd);

  return 0;
}