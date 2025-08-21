//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORTS 1024
#define MAX_HOSTNAME 1024

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(80),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", server_addr.sin_port);

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept() failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  if (getpeername(client_sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
    perror("getpeername() failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection from %s:%d...\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

  char buffer[1024];
  int bytes_read = read(client_sock, buffer, 1024);
  if (bytes_read < 0) {
    perror("read() failed");
    exit(EXIT_FAILURE);
  }

  printf("Received message: %s\n", buffer);

  int port = ntohs(client_addr.sin_port);
  printf("Client is listening on port %d...\n", port);

  char* message = "Hello, world!";
  send(client_sock, message, strlen(message), 0);

  close(client_sock);
  close(sock);

  return 0;
}