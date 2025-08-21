//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, len;
  struct sockaddr_in servaddr, cliaddr;

  // Create a TCP socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to the port
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 10);

  // Accept the first incoming connection
  len = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd == -1) {
    perror("accept");
    exit(1);
  }

  // Send a message to the client
  char *message = "Hello from the server!\n";
  send(newsockfd, message, strlen(message), 0);

  // Receive a message from the client
  char buffer[256];
  recv(newsockfd, buffer, sizeof(buffer), 0);
  printf("Received message from client: %s\n", buffer);

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}