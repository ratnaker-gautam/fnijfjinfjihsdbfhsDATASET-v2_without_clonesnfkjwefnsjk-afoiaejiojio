//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

// Function to introspect the server
void introspect() {
  printf("I am a chat server, listening on port %d.\n", PORT);
  printf("I am waiting for clients to connect...\n");
}

// Function to handle client requests
void handle_client(int sockfd) {
  char buffer[MAXLINE];
  int n;

  // Read the message from the client
  n = read(sockfd, buffer, MAXLINE);
  if (n == 0) {
    // The client has disconnected
    printf("Client disconnected.\n");
    close(sockfd);
    return;
  }

  // Echo the message back to the client
  write(sockfd, buffer, n);
}

int main() {
  // Introspect the server
  introspect();

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the port
  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for clients
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // Accept a client connection
    int connfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
    if (connfd == -1) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    // Handle the client request
    handle_client(connfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}