//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Set up server address
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(8080)
  };

  // Bind socket to address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept incoming connection
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept() failed");
      continue;
    }

    // Spawn recursive function to handle client connection
    handle_client(client_sock);

    // Close client socket
    close(client_sock);
  }

  return 0;
}

void handle_client(int client_sock) {
  char buffer[BUFFER_SIZE];
  int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
  if (bytes_read < 0) {
    perror("read() failed");
    exit(EXIT_FAILURE);
  }

  // Print received message
  printf("Received message from client: %s\n", buffer);

  // Send response back to client
  char *message = "Hello, client!";
  int bytes_written = write(client_sock, message, strlen(message));
  if (bytes_written < 0) {
    perror("write() failed");
    exit(EXIT_FAILURE);
  }

  // Recursively call handle_client() to handle next message
  handle_client(client_sock);
}