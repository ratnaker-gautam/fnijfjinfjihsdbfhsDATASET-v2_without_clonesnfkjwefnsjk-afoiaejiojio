//GEMINI-pro DATASET v1.0 Category: Networking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  // Socket variables
  int server_socket, client_socket;
  struct sockaddr_in server_address, client_address;
  socklen_t client_address_size;

  // Buffer for receiving data
  char buffer[1024];

  // Create server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Failed to create server socket");
    return -1;
  }

  // Initialize server address
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind server socket to address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Failed to bind server socket to address");
    return -1;
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) < 0) {
    perror("Failed to listen for incoming connections");
    return -1;
  }

  while (1) {
    // Accept incoming connection
    client_address_size = sizeof(client_address);
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_size);
    if (client_socket < 0) {
      perror("Failed to accept incoming connection");
      continue;
    }

    // Receive data from client
    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received < 0) {
      perror("Failed to receive data from client");
      continue;
    }

    // Process data (e.g., parse HTTP request headers)

    // Send response back to client
    char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>";
    int bytes_sent = send(client_socket, response, strlen(response), 0);
    if (bytes_sent < 0) {
      perror("Failed to send response to client");
      continue;
    }

    // Close client socket
    close(client_socket);
  }

  // Close server socket
  close(server_socket);

  return 0;
}