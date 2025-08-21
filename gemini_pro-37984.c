//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, len;
  struct sockaddr_in servaddr, cliaddr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Initialize the server address
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) != 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept an incoming connection
  len = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd < 0) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  // Send a message to the client
  char *message = "Hello, world!\n";
  int n = write(newsockfd, message, strlen(message));
  if (n < 0) {
    perror("write");
    exit(EXIT_FAILURE);
  }

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}