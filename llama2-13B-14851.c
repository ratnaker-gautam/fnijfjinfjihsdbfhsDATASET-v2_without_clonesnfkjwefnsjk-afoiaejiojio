//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: recursive
// server.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(struct sockaddr_in);
  char buffer[BUFFER_SIZE];

  // Create server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(1234);

  // Bind server socket to address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", server.sin_port);

  while (1) {
    // Accept incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
      perror("Accept failed");
      exit(1);
    }

    // Recursively handle incoming connection
    handle_client(client_sock);

    // Close client socket
    close(client_sock);
  }

  return 0;
}

void handle_client(int sock) {
  char buffer[BUFFER_SIZE];
  int bytes_read, bytes_written;

  // Read data from client
  bytes_read = read(sock, buffer, BUFFER_SIZE);
  if (bytes_read < 0) {
    perror("Read failed");
    exit(1);
  }

  // Process received data
  printf("Received message: %s\n", buffer);

  // Send response back to client
  strcpy(buffer, "Hello, client!");
  bytes_written = write(sock, buffer, strlen(buffer));
  if (bytes_written < 0) {
    perror("Write failed");
    exit(1);
  }
}