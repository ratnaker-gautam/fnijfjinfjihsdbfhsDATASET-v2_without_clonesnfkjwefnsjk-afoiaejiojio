//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

int main(int argc, char **argv) {
  int sockfd, newsockfd, n;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[MAXLINE];

  // Creating a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Setting up the server address
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);

  // Binding the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0) {
    perror("bind");
    exit(1);
  }

  // Listening for connections
  if (listen(sockfd, 5) != 0) {
    perror("listen");
    exit(1);
  }

  // Accepting a connection
  socklen_t len = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd == -1) {
    perror("accept");
    exit(1);
  }

  // Reading data from the client
  n = read(newsockfd, buffer, MAXLINE);
  if (n == -1) {
    perror("read");
    exit(1);
  }

  // Writing data to the client
  n = write(newsockfd, buffer, n);
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Closing the sockets
  close(newsockfd);
  close(sockfd);

  return 0;
}