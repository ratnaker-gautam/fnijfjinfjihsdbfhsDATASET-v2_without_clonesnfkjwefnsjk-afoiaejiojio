//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10

int main() {
  int server_fd, new_socket, valread;
  struct sockaddr_in address;
  int opt = 1;
  int addrlen = sizeof(address);
  char buffer[1024] = {0};
  char *hello = "Welcome to the surreal chat server!\n";
  
  // Create a surreal socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set the surreal socket options
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  // Bind the surreal socket
  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for surreal clients
  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept surreal clients
  while (1) {
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
    if (new_socket < 0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    // Send a surreal welcome message
    send(new_socket, hello, strlen(hello), 0);

    // Receive surreal messages from the client
    while (1) {
      valread = read(new_socket, buffer, 1024);
      if (valread == 0) {
        // Client has left the surreal chat
        printf("Client has left the surreal chat.\n");
        break;
      } else if (valread < 0) {
        // Error reading from client
        perror("read");
        exit(EXIT_FAILURE);
      }

      // Print the surreal message
      printf("Client: %s\n", buffer);

      // Send a surreal response to the client
      send(new_socket, buffer, strlen(buffer), 0);
    }
  }

  // Close the surreal socket
  close(server_fd);

  return 0;
}