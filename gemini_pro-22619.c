//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
  int sockfd, connfd, len;
  struct sockaddr_in servaddr, cliaddr;

  // Create a socket.
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Initialize the server address.
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  // Bind the socket to the server address.
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0) {
    perror("bind");
    exit(1);
  }

  // Listen for connections.
  if (listen(sockfd, 5) != 0) {
    perror("listen");
    exit(1);
  }

  // Accept a connection.
  len = sizeof(cliaddr);
  connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (connfd < 0) {
    perror("accept");
    exit(1);
  }

  // Read the message from the client.
  char buffer[MAXLINE];
  bzero(buffer, MAXLINE);
  read(connfd, buffer, MAXLINE);

  // Print the message from the client.
  printf("Message from client: %s\n", buffer);

  // Write a message to the client.
  char *message = "Thank you for your message!\n";
  write(connfd, message, strlen(message));

  // Close the connection.
  close(connfd);

  // Close the socket.
  close(sockfd);

  return 0;
}