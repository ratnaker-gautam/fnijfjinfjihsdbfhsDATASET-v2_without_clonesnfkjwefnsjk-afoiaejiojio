//Gemma-7B DATASET v1.0 Category: Networking ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 5000
#define SERVER_ADDR "localhost"

int main() {
  int sockfd, newsockfd, port;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[1024];

  // Set up the server socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Bind the server socket to a port
  serv_addr.sin_port = htons(SERVER_PORT);
  serv_addr.sin_family = AF_INET;
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    return 1;
  }

  // Listen for client connections
  listen(sockfd, 1);

  // Accept a client connection
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    return 1;
  }

  // Send a message to the client
  snprintf(buffer, 1024, "Hello, %s!", cli_addr.sin_addr.s_addr);
  write(newsockfd, buffer, strlen(buffer) + 1);

  // Close the client connection
  close(newsockfd);

  // Close the server socket
  close(sockfd);

  return 0;
}