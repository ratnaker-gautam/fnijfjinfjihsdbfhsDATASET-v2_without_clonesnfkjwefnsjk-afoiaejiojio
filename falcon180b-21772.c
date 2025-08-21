//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024
#define SERVER_PORT 8080

void error_handling(char *message);

int main(int argc, char *argv[]) {
  int sockfd, new_socket;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[BUF_SIZE];
  int opt = 1;
  int addrlen = sizeof(cli_addr);

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (sockfd == 0) {
    error_handling("socket failed");
    exit(1);
  }

  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                 sizeof(opt))) {
    error_handling("setsockopt");
    exit(1);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(SERVER_PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    error_handling("bind failed");
    exit(1);
  }

  if (listen(sockfd, 5) < 0) {
    error_handling("listen");
    exit(1);
  }

  while (1) {
    new_socket = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);

    if (new_socket < 0) {
      error_handling("accept");
      exit(1);
    }

    printf("New connection, socket fd is %d\n", new_socket);

    while (1) {
      bzero(buffer, BUF_SIZE);
      memset(buffer, 0, BUF_SIZE);

      if (recv(new_socket, buffer, BUF_SIZE, 0) <= 0) {
        error_handling("recv");
        exit(1);
      }

      printf("Received data: %s\n", buffer);

      if (send(new_socket, buffer, strlen(buffer), 0) < 0) {
        error_handling("send");
        exit(1);
      }
    }
  }

  return 0;
}

void error_handling(char *message) {
  perror(message);
  exit(1);
}