//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <dlfcn.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_CONNECTIONS 10
#define MAX_BUFFER_SIZE 1024

// Function to calculate the square root of a number
double square_root(double number) {
  return sqrt(number);
}

// Function to handle client requests
void handle_client(int client_socket) {
  // Declare variables
  char buffer[MAX_BUFFER_SIZE];
  int bytes_received;

  // Receive a message from the client
  bytes_received = recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);
  if (bytes_received <= 0) {
    perror("recv");
    return;
  }

  // Process the message
  double number = atof(buffer);
  double result = square_root(number);

  // Send the result back to the client
  sprintf(buffer, "%f", result);
  send(client_socket, buffer, strlen(buffer), 0);

  // Close the client socket
  close(client_socket);
}

int main() {
  // Declare variables
  int server_socket;
  struct sockaddr_in server_address;
  struct sockaddr_in client_address;
  socklen_t client_address_length;
  int client_socket;
  int port_number = 8080;

  // Create a server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the server socket to a port
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(port_number);
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CONNECTIONS) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Handle client connections
  while (1) {
    // Accept a client connection
    client_address_length = sizeof(client_address);
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Create a new thread to handle the client request
    handle_client(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return EXIT_SUCCESS;
}