//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

void error(char *message) {
  perror(message);
  exit(1);
}

int main() {
  int socket_fd, new_socket, addrlen;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd == 0)
    error("Error creating socket");

  memset(&server_addr, '0', sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(12345);

  if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    error("Error binding socket");

  if (listen(socket_fd, 5) < 0)
    error("Error listening on socket");

  addrlen = sizeof(client_addr);
  while (1) {
    new_socket = accept(socket_fd, (struct sockaddr *)&client_addr, &addrlen);
    if (new_socket < 0)
      error("Error accepting connection");

    send(new_socket, "Welcome to the server\n", 23, 0);

    while (1) {
      memset(buffer, 0, sizeof(buffer));
      recv(new_socket, buffer, sizeof(buffer), 0);
      if (strncmp(buffer, "quit", 4) == 0) {
        send(new_socket, "Goodbye!\n", 9, 0);
        break;
      } else {
        send(new_socket, buffer, strlen(buffer), 0);
      }
    }

    close(new_socket);
  }

  close(socket_fd);
  return 0;
}