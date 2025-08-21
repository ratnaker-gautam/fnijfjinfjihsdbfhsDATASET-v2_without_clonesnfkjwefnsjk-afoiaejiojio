//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 1024

int main() {
  int server_fd, client_fd;
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_CLIENT_LENGTH];

  // Create the server socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("Error creating server socket");
    exit(EXIT_FAILURE);
  }

  // Set address and port number for the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8888);

  // Bind the server socket to the address and port
  if (bind(server_fd, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding server socket");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("Error listening for incoming connections");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept an incoming connection
    if ((client_fd = accept(server_fd, (struct sockaddr*) &client_addr, &client_len)) < 0) {
      perror("Error accepting incoming connection");
      continue;
    }

    // Recursively handle the incoming connection
    handle_client(client_fd);

    // Close the client socket
    close(client_fd);
  }

  return 0;
}

void handle_client(int client_fd) {
  char buffer[MAX_CLIENT_LENGTH];
  int bytes_read;

  // Read data from the client socket
  bytes_read = read(client_fd, buffer, MAX_CLIENT_LENGTH);

  if (bytes_read < 0) {
    perror("Error reading from client socket");
    exit(EXIT_FAILURE);
  }

  // Print the received message
  printf("Received message: %s\n", buffer);

  // Recursively handle the client socket
  handle_client(client_fd);
}