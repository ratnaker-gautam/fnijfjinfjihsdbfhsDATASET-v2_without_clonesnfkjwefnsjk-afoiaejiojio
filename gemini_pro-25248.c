//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

int main() {
  int server_socket, client_socket, addr_len;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];
  fd_set read_fds;
  int max_fd;

  // Create a server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the server socket to the address
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CONNECTIONS) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Initialize the file descriptor set
  FD_ZERO(&read_fds);
  FD_SET(server_socket, &read_fds);
  max_fd = server_socket;

  // Main server loop
  while (1) {
    // Wait for incoming connections or data on existing connections
    select(max_fd + 1, &read_fds, NULL, NULL, NULL);

    // Check if there is a new incoming connection
    if (FD_ISSET(server_socket, &read_fds)) {
      addr_len = sizeof(client_addr);
      client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
      if (client_socket == -1) {
        perror("accept");
        continue;
      }

      // Add the client socket to the file descriptor set
      FD_SET(client_socket, &read_fds);
      if (client_socket > max_fd) {
        max_fd = client_socket;
      }

      printf("New client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
    }

    // Check for data on existing connections
    for (int i = 0; i <= max_fd; i++) {
      if (FD_ISSET(i, &read_fds) && i != server_socket) {
        int bytes_received = recv(i, buffer, sizeof(buffer), 0);
        if (bytes_received == -1) {
          perror("recv");
          close(i);
          FD_CLR(i, &read_fds);
          continue;
        } else if (bytes_received == 0) {
          // Client disconnected
          printf("Client disconnected from %d\n", i);
          close(i);
          FD_CLR(i, &read_fds);
          continue;
        }

        // Send the data back to the client
        if (send(i, buffer, bytes_received, 0) == -1) {
          perror("send");
          close(i);
          FD_CLR(i, &read_fds);
        }
      }
    }
  }

  // Close the server socket
  close(server_socket);

  return EXIT_SUCCESS;
}