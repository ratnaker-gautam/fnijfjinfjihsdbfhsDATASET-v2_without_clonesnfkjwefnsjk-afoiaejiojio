//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUF 1024

int main() {
  int listenfd, connfd;
  struct sockaddr_in servaddr, cliaddr;
  socklen_t clilen;
  char buf[MAX_BUF];
  int n;

  listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd < 0) {
    perror("socket");
    return -1;
  }

  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(8080);

  if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    return -1;
  }

  if (listen(listenfd, 10) < 0) {
    perror("listen");
    return -1;
  }

  for (;;) {
    clilen = sizeof(cliaddr);
    connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
    if (connfd < 0) {
      perror("accept");
      continue;
    }

    n = read(connfd, buf, MAX_BUF - 1);
    if (n < 0) {
      perror("read");
      close(connfd);
      continue;
    }
    buf[n] = '\0';

    printf("%s", buf);

    n = write(connfd, buf, n);
    if (n < 0) {
      perror("write");
      close(connfd);
      continue;
    }

    close(connfd);
  }

  close(listenfd);

  return 0;
}