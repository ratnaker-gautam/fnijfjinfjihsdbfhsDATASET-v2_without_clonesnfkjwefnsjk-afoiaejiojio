//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 6666

int main() {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;
  char buffer[256];

  // Create server socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket");
    exit(1);
  }

  // Set server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind server to address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_fd, 5) < 0) {
    perror("listen");
    exit(1);
  }

  // Accept incoming connection
  client_addr_len = sizeof(client_addr);
  client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_fd < 0) {
    perror("accept");
    exit(1);
  }

  // Send message to client
  strcpy(buffer, "Welcome to the post-apocalyptic wasteland!");
  if (send(client_fd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Receive message from client
  memset(buffer, 0, sizeof(buffer));
  if (recv(client_fd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }

  // Print message from client
  printf("Client: %s\n", buffer);

  // Close client connection
  close(client_fd);

  // Close server socket
  close(server_fd);

  return 0;
}