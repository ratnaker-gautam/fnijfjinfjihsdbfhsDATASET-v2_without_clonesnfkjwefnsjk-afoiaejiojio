//GEMINI-pro DATASET v1.0 Category: Networking ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, cli_addr;
  int port = 8080;

  // Create a TCP socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  // Initialize the server address
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(port);
  serv_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(1);
  }

  // Accept an incoming connection
  int clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("accept");
    exit(1);
  }

  // Send a message to the client
  char *message = "Hello, world!";
  int n = send(newsockfd, message, strlen(message), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  // Close the client socket
  close(newsockfd);

  // Close the server socket
  close(sockfd);

  return 0;
}