//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

#define MAX_BUFFER_SIZE 4096

int main() {
  int sockfd, newsockfd, clientfd, port, nread, nwrite;
  char buf[MAX_BUFFER_SIZE];
  struct sockaddr_in serverSock, clientSock;
  socklen_t clientSockLen;

  port = 8080;
  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  serverSock.sin_family = AF_INET;
  serverSock.sin_port = htons(port);
  serverSock.sin_addr.s_addr = INADDR_ANY;

  bind(sockfd, (struct sockaddr *)&serverSock, sizeof(serverSock));

  while (1) {
    clientSockLen = sizeof(clientSock);
    newsockfd = accept(sockfd, (struct sockaddr *)&clientSock, &clientSockLen);

    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    clientfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (clientfd < 0) {
      perror("Error creating client socket");
      close(newsockfd);
      continue;
    }

    nread = read(newsockfd, buf, MAX_BUFFER_SIZE);
    if (nread < 0) {
      perror("Error reading from client");
      close(newsockfd);
      close(clientfd);
      continue;
    }

    nwrite = write(clientfd, buf, nread);
    if (nwrite < 0) {
      perror("Error writing to client");
      close(newsockfd);
      close(clientfd);
      continue;
    }

    close(newsockfd);
    close(clientfd);
  }

  return 0;
}