//GEMINI-pro DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  serv_addr.sin_port = htons(5000);

  if (bind(listenfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  if (listen(listenfd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  int connfd;
  struct sockaddr_in cli_addr;
  socklen_t cli_len = sizeof(cli_addr);

  while (1) {
    connfd = accept(listenfd, (struct sockaddr *)&cli_addr, &cli_len);
    if (connfd == -1) {
      perror("accept");
      return EXIT_FAILURE;
    }

    char recvbuf[1024];
    int n = read(connfd, recvbuf, sizeof(recvbuf));
    if (n == -1) {
      perror("read");
      return EXIT_FAILURE;
    }

    printf("Received: %s", recvbuf);

    char sendbuf[] = "Hello from server!";
    if (write(connfd, sendbuf, strlen(sendbuf)) == -1) {
      perror("write");
      return EXIT_FAILURE;
    }

    close(connfd);
  }

  close(listenfd);

  return EXIT_SUCCESS;
}