//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd, port, clientlen;
  char buffer[BUFFER_SIZE];
  struct sockaddr_in server_addr, client_addr;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Socket error");
    exit(1);
  }

  // Bind to port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Bind error");
    exit(1);
  }

  // Listen for connections
  listen(sockfd, &clientlen);

  // Accept connection
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
  if (newsockfd < 0) {
    perror("Accept error");
    exit(1);
  }

  // Send and receive data
  printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);
  while (1) {
    // Receive data
    int bytes_received = recv(newsockfd, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
      perror("Receive error");
      break;
    }

    // Print data
    printf("Received: %s\n", buffer);

    // Send data
    int bytes_sent = send(newsockfd, buffer, bytes_received, 0);
    if (bytes_sent < 0) {
      perror("Send error");
      break;
    }

    // Check if client has disconnected
    if (bytes_received == 0) {
      break;
    }
  }

  // Close connections
  close(newsockfd);
  close(sockfd);

  return 0;
}