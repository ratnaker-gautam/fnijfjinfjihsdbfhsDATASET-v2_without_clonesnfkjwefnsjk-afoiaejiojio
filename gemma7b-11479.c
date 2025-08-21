//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CONN 10

int main() {
  int sockfd, newsockfd, clientlen, n, port = 8080;
  char buffer[1024], message[1024];
  struct sockaddr_in server_addr, client_addr;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Listen for connections
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // Accept connections
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, (int *) &clientlen);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Receive message
  n = recv(newsockfd, buffer, 1024, 0);
  if (n < 0) {
    perror("Error receiving message");
    exit(1);
  }

  // Process message
  printf("Client: %s\n", buffer);
  sprintf(message, "Server: Hello, %s!", buffer);

  // Send response
  n = send(newsockfd, message, strlen(message), 0);
  if (n < 0) {
    perror("Error sending response");
    exit(1);
  }

  // Close connection
  close(newsockfd);

  return 0;
}