//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PORT 8080
#define MAX_LINE 1024
#define MAX_PATH 256

void handle_request(int connfd) {
  char buf[MAX_LINE];
  char path[MAX_PATH] = {0};
  int fd;
  int n;

  if ((n = read(connfd, buf, MAX_LINE)) < 0) {
    perror("read");
    close(connfd);
    return;
  }

  if (n == 0) {
    close(connfd);
    return;
  }

  if (sscanf(buf, "GET %s HTTP/1.1", path) != 1) {
    snprintf(buf, MAX_LINE, "HTTP/1.1 400 Bad Request\n\n");
    write(connfd, buf, strlen(buf));
    close(connfd);
    return;
  }

  if ((fd = open(path, O_RDONLY)) < 0) {
    snprintf(buf, MAX_LINE, "HTTP/1.1 404 Not Found\n\n");
    write(connfd, buf, strlen(buf));
    close(connfd);
    return;
  }

  snprintf(buf, MAX_LINE, "HTTP/1.1 200 OK\n\n");
  write(connfd, buf, strlen(buf));

  while ((n = read(fd, buf, MAX_LINE)) > 0) {
    write(connfd, buf, n);
  }

  close(fd);
  close(connfd);
}

int main() {
  int listenfd, connfd;
  struct sockaddr_in servaddr;

  if ((listenfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  if (listen(listenfd, 10) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    if ((connfd = accept(listenfd, (struct sockaddr *)NULL, NULL)) < 0) {
      perror("accept");
      continue;
    }

    handle_request(connfd);
  }

  close(listenfd);
  exit(EXIT_SUCCESS);
}