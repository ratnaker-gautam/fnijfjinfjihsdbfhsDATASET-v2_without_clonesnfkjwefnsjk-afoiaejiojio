//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define IP_ADDRESS "127.0.0.1"

int main() {
  int sockfd, connfd, len;
  struct sockaddr_in servaddr, cliaddr;

  // Creating the socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Setting up the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = inet_addr(IP_ADDRESS);
  servaddr.sin_port = htons(PORT);

  // Binding the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listening for connections
  if (listen(sockfd, 5) < 0) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  // Accepting a connection
  len = sizeof(cliaddr);
  connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (connfd < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  // Send a message to the client
  char *message = "Hello from the server!";
  send(connfd, message, strlen(message), 0);

  // Receive a message from the client
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  recv(connfd, buffer, sizeof(buffer), 0);

  // Print the message received from the client
  printf("Message received from the client: %s\n", buffer);

  // Closing the connection
  close(connfd);
  close(sockfd);

  return 0;
}