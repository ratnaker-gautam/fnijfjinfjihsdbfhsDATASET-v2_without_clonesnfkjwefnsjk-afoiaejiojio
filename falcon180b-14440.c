//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define BACKLOG 10

int main() {
  int server_socket, client_socket;
  struct sockaddr_in server_addr, client_addr;
  int addrlen;

  if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  if (listen(server_socket, BACKLOG) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  while (1) {
    addrlen = sizeof(client_addr);
    if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    char buffer[BUFFER_SIZE];
    while (1) {
      bzero(buffer, BUFFER_SIZE);
      if (read(client_socket, buffer, BUFFER_SIZE) <= 0) {
        printf("Client disconnected\n");
        close(client_socket);
        break;
      }

      printf("Received message: %s", buffer);
      send(client_socket, buffer, strlen(buffer), 0);
    }
  }

  close(server_socket);
  return 0;
}