//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUF_SIZE 1024

int main() {
  int sockfd, clientfd;
  struct sockaddr_in server_addr, client_addr;
  char buf[BUF_SIZE];
  int n;

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(1);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(8080);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(1);
  }

  while (1) {
    socklen_t client_addr_len = sizeof(client_addr);
    if ((clientfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
      perror("accept");
      continue;
    }

    while ((n = read(clientfd, buf, BUF_SIZE)) > 0) {
      if (send(clientfd, buf, n, 0) < 0) {
        perror("send");
        break;
      }
    }

    if (n < 0) {
      perror("read");
    }

    close(clientfd);
  }

  close(sockfd);
  return 0;
}