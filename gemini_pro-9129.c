//GEMINI-pro DATASET v1.0 Category: Networking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
  int sockfd, connfd, len;
  struct sockaddr_in servaddr, cliaddr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  if (listen(sockfd, 5) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  printf("Server is waiting for a client...\n");

  len = sizeof(cliaddr);
  connfd = accept(sockfd, (struct sockaddr*)&cliaddr, &len);
  if (connfd == -1) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  printf("Client connected\n");

  char buffer[MAXLINE];
  while (1) {
    bzero(buffer, MAXLINE);

    int n = read(connfd, buffer, MAXLINE);
    if (n == 0) {
      printf("Client disconnected\n");
      break;
    } else if (n == -1) {
      perror("read");
      break;
    }

    printf("Received message: %s\n", buffer);

    char* response = "Hello from the server!";
    write(connfd, response, strlen(response));
  }

  close(connfd);
  close(sockfd);

  return EXIT_SUCCESS;
}