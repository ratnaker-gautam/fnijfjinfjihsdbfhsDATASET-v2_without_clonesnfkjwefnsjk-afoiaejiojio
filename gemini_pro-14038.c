//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int listenfd, connfd;
  struct sockaddr_in servaddr;
  char buf[1024];

  listenfd = socket(AF_INET, SOCK_STREAM, 0);
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(8080);

  bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
  listen(listenfd, 10);

  while (1) {
    connfd = accept(listenfd, (struct sockaddr *)NULL, NULL);
    if (connfd < 0) {
      perror("Could not accept connection");
      continue;
    }

    read(connfd, buf, sizeof(buf));

    printf("Received request:\n%s\n", buf);

    char *method = strtok(buf, " ");
    char *uri = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    printf("Method: %s\n", method);
    printf("URI: %s\n", uri);
    printf("Version: %s\n", version);

    if (strcmp(method, "GET") == 0) {
      char *host = strtok(uri, "/");
      char *path = strtok(NULL, "\0");

      printf("Host: %s\n", host);
      printf("Path: %s\n", path);

      int hostfd = socket(AF_INET, SOCK_STREAM, 0);
      struct sockaddr_in hostaddr;
      bzero(&hostaddr, sizeof(hostaddr));
      hostaddr.sin_family = AF_INET;
      hostaddr.sin_addr.s_addr = inet_addr(host);
      hostaddr.sin_port = htons(80);

      connect(hostfd, (struct sockaddr *)&hostaddr, sizeof(hostaddr));

      char request[1024];
      sprintf(request, "%s %s %s\r\nHost: %s\r\n\r\n", method, path, version, host);

      write(hostfd, request, strlen(request));

      char response[1024];
      read(hostfd, response, sizeof(response));

      write(connfd, response, strlen(response));
    }

    close(connfd);
  }

  close(listenfd);

  return 0;
}