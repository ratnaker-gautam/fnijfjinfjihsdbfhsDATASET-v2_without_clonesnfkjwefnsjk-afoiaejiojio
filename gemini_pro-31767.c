//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
  int server_socket, client_socket;
  struct sockaddr_in server_address, client_address;
  socklen_t client_address_length;
  char buffer[1024];

  // Create the server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Error creating server socket");
    return EXIT_FAILURE;
  }

  // Set the server address
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(8080);

  // Bind the server socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("Error binding server socket to server address");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) == -1) {
    perror("Error listening for incoming connections");
    return EXIT_FAILURE;
  }

  // Accept incoming connections
  while (1) {
    client_address_length = sizeof(client_address);
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket == -1) {
      perror("Error accepting incoming connection");
      continue;
    }

    // Read the HTTP request from the client
    memset(buffer, 0, sizeof(buffer));
    if (read(client_socket, buffer, sizeof(buffer)) == -1) {
      perror("Error reading HTTP request from client");
      continue;
    }

    // Parse the HTTP request
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *http_version = strtok(NULL, "\r\n");

    // Send the HTTP response to the client
    char *response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>";
    if (write(client_socket, response, strlen(response)) == -1) {
      perror("Error sending HTTP response to client");
      continue;
    }

    // Close the client socket
    if (close(client_socket) == -1) {
      perror("Error closing client socket");
      continue;
    }
  }

  // Close the server socket
  if (close(server_socket) == -1) {
    perror("Error closing server socket");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}