//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LINE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
  int listen_socket, client_socket;
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_LINE];
  int addrlen;
  int bytes_received;

  listen_socket = socket(AF_INET, SOCK_STREAM, 0);

  if (listen_socket == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(listen_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  if (listen(listen_socket, 3) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  printf("Proxy server started on port %d\n", PORT);

  while (1) {
    addrlen = sizeof(client_addr);
    client_socket = accept(listen_socket, (struct sockaddr *) &client_addr, &addrlen);

    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    while ((bytes_received = recv(client_socket, buffer, MAX_LINE, 0)) > 0) {
      send(client_socket, buffer, bytes_received, 0);
    }

    close(client_socket);
  }

  return 0;
}