//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: protected
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

#define MAXLINE 1024

int main(int argc, char **argv) {
  int listenfd, connfd;
  struct sockaddr_in servaddr;
  char buff[MAXLINE];
  int n;

  // Creating a TCP socket
  if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket error");
    exit(1);
  }

  // Setting up the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(8080);

  // Binding the socket to the server address
  if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind error");
    exit(1);
  }

  // Listening for incoming connections
  if (listen(listenfd, 10) < 0) {
    perror("listen error");
    exit(1);
  }

  // Accept the incoming connection
  if ((connfd = accept(listenfd, (struct sockaddr *)NULL, NULL)) < 0) {
    perror("accept error");
    exit(1);
  }

  // Read the message from the client
  n = read(connfd, buff, MAXLINE);
  buff[n] = '\0';
  printf("Received message from client: %s\n", buff);

  // Write the message back to the client
  n = write(connfd, buff, strlen(buff));
  if (n < 0) {
    perror("write error");
    exit(1);
  }

  // Close the connection
  close(connfd);
  close(listenfd);

  return 0;
}