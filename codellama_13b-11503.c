//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUF_SIZE];
  int n;

  // Create socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) {
    perror("socket");
    exit(1);
  }

  // Set up address structure
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) == -1) {
    perror("listen");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept incoming connection
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == -1) {
      perror("accept");
      exit(1);
    }

    printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Read data from client
    memset(buffer, 0, BUF_SIZE);
    n = read(client_fd, buffer, BUF_SIZE);
    if (n < 0) {
      perror("read");
      exit(1);
    }

    // Send data back to client
    n = write(client_fd, buffer, n);
    if (n < 0) {
      perror("write");
      exit(1);
    }

    // Close connection
    close(client_fd);
  }

  close(server_fd);
  return 0;
}