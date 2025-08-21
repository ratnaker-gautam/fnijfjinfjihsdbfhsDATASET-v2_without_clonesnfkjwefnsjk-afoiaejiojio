//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define BACKLOG 10
#define BUF_SIZE 1024

int main() {
  int sockfd, newsockfd, addrlen, clilen;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[BUF_SIZE];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket failed");
    exit(1);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind failed");
    exit(2);
  }

  if (listen(sockfd, BACKLOG) == -1) {
    perror("listen failed");
    exit(3);
  }

  addrlen = sizeof(cliaddr);
  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &addrlen);
    if (newsockfd == -1) {
      perror("accept failed");
      exit(4);
    }

    memset(buffer, 0, BUF_SIZE);
    send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);
    while (1) {
      int bytes_received = recv(newsockfd, buffer, BUF_SIZE, 0);
      if (bytes_received == 0) {
        break;
      } else if (bytes_received == -1) {
        perror("recv failed");
        exit(5);
      }

      buffer[bytes_received-1] = 0;
      printf("Received message: %s\n", buffer);

      if (strcmp(buffer, "exit") == 0) {
        break;
      }

      memset(buffer, 0, BUF_SIZE);
      send(newsockfd, "Message received!\n", strlen("Message received!\n"), 0);
    }

    close(newsockfd);
  }

  close(sockfd);
  return 0;
}