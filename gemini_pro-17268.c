//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Donald Knuth
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <time.h>

#define PORT 8080

int main() {
  struct sockaddr_in addr;
  int sockfd, connfd;
  time_t t;
  char buf[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation failed.");
    return -1;
  }

  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("Socket binding failed.");
    return -1;
  }

  if (listen(sockfd, 5) < 0) {
    perror("Listen failed.");
    return -1;
  }

  while (1) {
    connfd = accept(sockfd, NULL, NULL);
    if (connfd < 0) {
      perror("Connection acceptance failed.");
      continue;
    }

    t = time(NULL);
    snprintf(buf, sizeof(buf), "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>It is %s</h1></body></html>", ctime(&t));

    write(connfd, buf, strlen(buf));
    close(connfd);
  }

  close(sockfd);
  return 0;
}