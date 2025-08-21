//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT "8080"
#define BACKLOG 10

int main() {
  int listen_fd, conn_fd;
  struct sockaddr_in serv_addr, cli_addr;
  int opt = 1;
  char buffer[1024];

  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd == -1) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(atoi(PORT));

  if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  if (listen(listen_fd, BACKLOG) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
    if (conn_fd < 0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
      memset(buffer, 0, sizeof(buffer));
      int bytes_received = recv(conn_fd, buffer, sizeof(buffer), 0);
      if (bytes_received <= 0) {
        if (bytes_received == 0) {
          printf("Client disconnected\n");
        } else {
          perror("recv");
        }
        break;
      }

      printf("Received message: %s\n", buffer);

      send(conn_fd, buffer, strlen(buffer), 0);
    }

    close(conn_fd);
  }

  close(listen_fd);
  return 0;
}