//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE 1024

void error(const char *msg) {
  perror(msg);
  exit(1);
}

int main(int argc, char **argv) {
  int listen_fd, conn_fd;
  struct sockaddr_in listen_addr, conn_addr;
  int addrlen;
  char buffer[MAX_LINE];

  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd == -1) {
    error("socket");
  }

  listen_addr.sin_family = AF_INET;
  listen_addr.sin_port = htons(8080);
  listen_addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) == -1) {
    error("bind");
  }

  if (listen(listen_fd, 5) == -1) {
    error("listen");
  }

  while (1) {
    addrlen = sizeof(conn_addr);
    conn_fd = accept(listen_fd, (struct sockaddr *)&conn_addr, &addrlen);
    if (conn_fd == -1) {
      error("accept");
    }

    printf("Connection from %s:%d\n", inet_ntoa(conn_addr.sin_addr), ntohs(conn_addr.sin_port));

    while (1) {
      memset(buffer, 0, MAX_LINE);
      if (recv(conn_fd, buffer, MAX_LINE, 0) <= 0) {
        break;
      }

      printf("Received: %s", buffer);

      send(conn_fd, buffer, strlen(buffer), 0);
    }

    close(conn_fd);
  }

  close(listen_fd);
  return 0;
}