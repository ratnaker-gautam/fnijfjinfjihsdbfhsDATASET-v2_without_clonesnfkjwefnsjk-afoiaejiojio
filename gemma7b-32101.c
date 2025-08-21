//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8888

int main() {
  int sockfd, newsockfd, clientlen, n, i;
  char buf[4096], msg[4096], host[256], port[6];
  struct sockaddr_in client_addr, server_addr;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind to port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for connections
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, (int *) &clientlen);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Get client information
    getpeername(newsockfd, host, port);
    printf("Client connected from %s:%s\n", host, port);

    // Send welcome message
    strcpy(msg, "Welcome to the proxy server!");
    write(newsockfd, msg, strlen(msg));

    // Proxy loop
    while (1) {
      // Receive data from client
      n = read(newsockfd, buf, 4096);
      if (n < 0) {
        perror("Error reading from client");
        break;
      }

      // If client sends end-of-file, break out of loop
      if (buf[0] == '\0') {
        break;
      }

      // Forward data to server
      write(sockfd, buf, n);

      // Receive data from server
      n = read(sockfd, buf, 4096);
      if (n < 0) {
        perror("Error reading from server");
        break;
      }

      // Forward data to client
      write(newsockfd, buf, n);
    }

    // Close connection
    close(newsockfd);
  }

  return 0;
}