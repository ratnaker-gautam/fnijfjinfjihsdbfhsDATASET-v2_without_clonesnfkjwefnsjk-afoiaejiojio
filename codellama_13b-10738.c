//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];
  int n;

  // Create socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set address and port
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8888);

  // Bind socket
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  // Accept incoming connections
  client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
  if (client_fd < 0) {
    perror("accept failed");
    exit(1);
  }

  // Receive message from client
  n = recv(client_fd, buffer, 256, 0);
  if (n < 0) {
    perror("recv failed");
    exit(1);
  }

  // Echo message back to client
  n = send(client_fd, buffer, n, 0);
  if (n < 0) {
    perror("send failed");
    exit(1);
  }

  // Close socket
  close(client_fd);
  close(server_fd);

  return 0;
}