//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
  int sockfd, port, n, i, srvr_port, client_port;
  char buffer[1024];
  struct sockaddr_in srvr_addr, client_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  srvr_port = 8080;
  srvr_addr.sin_family = AF_INET;
  srvr_addr.sin_port = htons(srvr_port);
  if (bind(sockfd, (struct sockaddr *)&srvr_addr, sizeof(srvr_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  n = listen(sockfd, 5);
  if (n < 0) {
    perror("Error listening");
    exit(1);
  }

  // Accept a client connection
  client_port = 0;
  client_addr.sin_family = AF_INET;
  client_addr.sin_port = htons(client_port);
  i = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (i < 0) {
    perror("Error accepting client connection");
    exit(1);
  }

  // Send a message to the client
  sprintf(buffer, "Hello, world!");
  write(i, buffer, strlen(buffer));

  // Close the client connection
  close(i);

  // Close the socket
  close(sockfd);

  return 0;
}