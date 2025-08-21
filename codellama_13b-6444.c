//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define SERVER_PORT 8080

int main(int argc, char *argv[]) {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUF_SIZE];

  // Create a socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the socket to reuse the address
  int opt = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
    perror("setsockopt");
    exit(1);
  }

  // Initialize the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(SERVER_PORT);

  // Bind the socket to the server address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen on the socket
  if (listen(server_fd, 3) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept a connection
  client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
  if (client_fd == -1) {
    perror("accept");
    exit(1);
  }

  // Receive a message from the client
  if (recv(client_fd, buffer, BUF_SIZE, 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the received message
  printf("Received message: %s\n", buffer);

  // Send a message back to the client
  if (send(client_fd, "Hello, client!", 13, 0) == -1) {
    perror("send");
    exit(1);
  }

  // Close the socket
  close(server_fd);
  close(client_fd);

  return 0;
}