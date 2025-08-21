//Gemma-7B DATASET v1.0 Category: Chat server ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd, clientlen, port;
  struct sockaddr_in server_addr, client_addr;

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
  while (1) {
    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Send a welcome message to the client
    char message[] = "Welcome to the C Chat server!";
    send(newsockfd, message, strlen(message), 0);

    // Receive a message from the client
    char buffer[BUFFER_SIZE];
    int bytes_received = recv(newsockfd, buffer, BUFFER_SIZE, 0);
    if (bytes_received < 0) {
      perror("Error receiving message");
      continue;
    }

    // Print the message to the server console
    printf("Client: %s: %s\n", client_addr.sin_addr.s_addr, buffer);

    // Close the client connection
    close(newsockfd);
  }

  return 0;
}