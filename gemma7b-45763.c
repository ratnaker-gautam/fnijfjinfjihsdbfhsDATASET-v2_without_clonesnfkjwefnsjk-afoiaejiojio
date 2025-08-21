//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define SERVER_PORT 25
#define MAX_BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd, port;
  char buffer[MAX_BUFFER_SIZE];
  struct sockaddr_in server_addr, client_addr;
  int client_len, server_len, n;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  listen(sockfd, &client_len);

  // Accept a client connection
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
  if (newsockfd < 0) {
    perror("Error accepting client connection");
    exit(1);
  }

  // Send a welcome message to the client
  sprintf(buffer, "Hello, %s!", client_addr.sin_addr.s_addr);
  n = write(newsockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("Error sending message");
    exit(1);
  }

  // Close the client connection
  close(newsockfd);

  return 0;
}