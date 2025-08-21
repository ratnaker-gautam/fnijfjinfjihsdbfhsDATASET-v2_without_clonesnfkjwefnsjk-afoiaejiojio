//GEMINI-pro DATASET v1.0 Category: Networking ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number to listen on
#define PORT 8080

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to the port
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  // Accept the first incoming connection
  struct sockaddr_in cli_addr;
  socklen_t cli_len = sizeof(cli_addr);
  int newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &cli_len);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Read the message from the client
  char buffer[256];
  memset(buffer, 0, sizeof(buffer));
  if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
    perror("Error reading from socket");
    exit(1);
  }

  // Print the message from the client
  printf("Message from client: %s\n", buffer);

  // Write a message back to the client
  const char *message = "Hello from the server!";
  if (write(newsockfd, message, strlen(message)) < 0) {
    perror("Error writing to socket");
    exit(1);
  }

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}