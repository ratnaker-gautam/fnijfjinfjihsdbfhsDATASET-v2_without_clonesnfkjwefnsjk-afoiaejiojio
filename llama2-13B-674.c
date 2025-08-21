//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 2048

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket failed:");
    exit(1);
  }

  // server side
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(1234)
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Bind failed:");
    exit(1);
  }

  if (listen(sock, 5) < 0) {
    perror("Listen failed:");
    exit(1);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  char buffer[MAX_CLIENT_LENGTH];
  socklen_t client_len = sizeof(struct sockaddr_in);
  int client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);
  if (client_sock < 0) {
    perror("Accept failed:");
    exit(1);
  }

  printf("Client connected from IP: %s, port %d...\n",
         inet_ntoa(server_addr.sin_addr), server_addr.sin_port);

  // client side
  struct sockaddr_in client_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(1234)
  };

  if (getsockname(client_sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
    perror("Getsockname failed:");
    exit(1);
  }

  printf("Client socket: %d, client IP: %s, client port: %d...\n",
         client_sock, inet_ntoa(client_addr.sin_addr), client_addr.sin_port);

  char send_buffer[] = "Hello, client!";
  send(client_sock, send_buffer, strlen(send_buffer), 0);

  char recv_buffer[MAX_CLIENT_LENGTH];
  recv(client_sock, recv_buffer, MAX_CLIENT_LENGTH, 0);
  printf("Received message: %s\n", recv_buffer);

  close(client_sock);

  return 0;
}