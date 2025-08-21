//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock_fd, client_sock_fd;
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in server_addr, client_addr;
  char buffer[BUFFER_SIZE];
  int bytes_read, bytes_written;
  char *message;
  int i, j;

  // Create the server socket
  sock_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (sock_fd < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number for the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8888);

  // Bind the server socket to the address and port
  if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock_fd, MAX_CLIENT_CONNECTIONS) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", server_addr.sin_port);

  while (1) {
    // Accept an incoming connection
    client_sock_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock_fd < 0) {
      perror("Accept failed");
      continue;
    }

    // Read data from the client
    bytes_read = read(client_sock_fd, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Read failed");
      close(client_sock_fd);
      continue;
    }

    // Print the received message
    message = buffer;
    printf("Received message from client: %s\n", message);

    // Send a response back to the client
    message = "Hello, client!";
    bytes_written = write(client_sock_fd, message, strlen(message));
    if (bytes_written < 0) {
      perror("Write failed");
      close(client_sock_fd);
    }

    // Close the client socket
    close(client_sock_fd);
  }

  return 0;
}