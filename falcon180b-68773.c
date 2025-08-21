//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 2048

int main(int argc, char *argv[]) {
  int proxy_socket, client_socket, server_socket;
  struct sockaddr_in proxy_addr, client_addr, server_addr;
  int opt = 1;
  char buffer[BUFFER_SIZE];
  int addr_len;
  int bytes_received;

  proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (proxy_socket == -1) {
    printf("Error creating socket\n");
    exit(1);
  }

  setsockopt(proxy_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  proxy_addr.sin_family = AF_INET;
  proxy_addr.sin_port = htons(8080);
  proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
    printf("Error binding socket\n");
    exit(1);
  }

  if (listen(proxy_socket, 5) == -1) {
    printf("Error listening on socket\n");
    exit(1);
  }

  while (1) {
    addr_len = sizeof(client_addr);
    client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, &addr_len);
    if (client_socket == -1) {
      printf("Error accepting connection\n");
      exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
      printf("Error connecting to server\n");
      exit(1);
    }

    while (1) {
      bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
      if (bytes_received <= 0) {
        break;
      }

      send(server_socket, buffer, bytes_received, 0);

      bytes_received = recv(server_socket, buffer, BUFFER_SIZE, 0);
      if (bytes_received <= 0) {
        break;
      }

      send(client_socket, buffer, bytes_received, 0);
    }

    close(client_socket);
    close(server_socket);
  }

  return 0;
}