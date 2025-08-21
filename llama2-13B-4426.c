//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 10

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(0),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  listen(sock, MAX_CONNECTIONS);

  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  int client_sock = accept(sock, (struct sockaddr*) &client_addr, &client_len);

  if (client_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  char buffer[1024];
  int bytes_read = recv(client_sock, buffer, 1024, 0);

  if (bytes_read < 0) {
    perror("Receiving failed");
    exit(EXIT_FAILURE);
  }

  printf("Received message: %s\n", buffer);

  char *message = "Hello, client!";
  send(client_sock, message, strlen(message), 0);

  close(client_sock);

  for (int i = 0; i < PORT_RANGE; i++) {
    struct sockaddr_in port_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(i),
      .sin_addr.s_addr = INADDR_ANY
    };

    socklen_t port_len = sizeof(port_addr);
    int port_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (port_sock < 0) {
      perror("Socket creation failed");
      continue;
    }

    if (connect(port_sock, (struct sockaddr*) &port_addr, sizeof(port_addr)) < 0) {
      perror("Connect failed");
      close(port_sock);
      continue;
    }

    char buffer[1024];
    int bytes_read = recv(port_sock, buffer, 1024, 0);

    if (bytes_read < 0) {
      perror("Receiving failed");
      close(port_sock);
      continue;
    }

    printf("Received message from port %d: %s\n", ntohs(port_addr.sin_port), buffer);

    char *message = "Hello, port!";
    send(port_sock, message, strlen(message), 0);

    close(port_sock);
  }

  close(sock);

  return 0;
}