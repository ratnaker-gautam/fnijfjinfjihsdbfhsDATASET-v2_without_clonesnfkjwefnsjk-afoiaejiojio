//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, clientlen;
  struct sockaddr_in servaddr, cliaddr;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd == -1) {
    perror("Socket error");
    exit(1);
  }

  // Bind socket to port
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("Bind error");
    exit(1);
  }

  // Listen for clients
  listen(sockfd, &clientlen);

  // Client connection
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clientlen);
  if (newsockfd == -1) {
    perror("Accept error");
    exit(1);
  }

  // Client communication
  char msg[1024];
  recv(newsockfd, msg, 1024, 0);
  printf("Client: %s\n", msg);
  send(newsockfd, msg, strlen(msg) + 1, 0);

  // Close client connection
  close(newsockfd);

  // Close server socket
  close(sockfd);

  return 0;
}