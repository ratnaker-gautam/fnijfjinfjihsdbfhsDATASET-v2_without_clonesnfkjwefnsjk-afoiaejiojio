//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_LINE 1024

int main() {
  int sockfd;
  char buffer[MAX_LINE];
  char *hello = "Hello from TCP server!";

  // Creating a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Initialize sockaddr_in
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  // Bind the socket
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, 10) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connection
  int connfd;
  if ((connfd = accept(sockfd, (struct sockaddr *)NULL, NULL)) == -1) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  // Send message to client
  if (send(connfd, hello, strlen(hello), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Close the socket
  close(sockfd);
  return 0;
}