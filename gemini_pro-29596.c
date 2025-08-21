//GEMINI-pro DATASET v1.0 Category: Networking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

int main() {
  int server_fd, client_fd, valread;
  struct sockaddr_in address;
  int addrlen = sizeof(address);
  char buffer[1024] = {0};

  // Create a socket.
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set socket options.
  int opt = 1;
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("Setsockopt failed");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the address.
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);
  if (bind(server_fd, (struct sockaddr*)&address, addrlen) < 0) {
    perror("Bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections.
  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections.
  while (1) {
    if ((client_fd = accept(server_fd, (struct sockaddr*)&address, &addrlen)) < 0) {
      perror("Accept failed");
      continue;
    }

    // Read data from the client.
    valread = read(client_fd, buffer, 1024);
    if (valread < 0) {
      perror("Read failed");
      close(client_fd);
      continue;
    }

    // Write data to the client.
    char* response = "Hello, world!";
    if (write(client_fd, response, strlen(response)) < 0) {
      perror("Write failed");
      close(client_fd);
      continue;
    }

    // Close the client connection.
    close(client_fd);
  }

  // Close the server socket.
  close(server_fd);

  return 0;
}