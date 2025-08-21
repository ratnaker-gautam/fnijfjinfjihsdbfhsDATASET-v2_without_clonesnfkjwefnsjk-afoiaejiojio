//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Constants
#define PORT 6000
#define MAX_CLIENTS 10

// Function prototypes
int create_server_socket(int port);
int accept_client_connection(int server_socket);
void handle_client_connection(int client_socket);
void close_socket(int socket);

int main() {
  int server_socket, client_socket;

  // Create the server socket
  server_socket = create_server_socket(PORT);
  if (server_socket == -1) {
    perror("Error creating server socket");
    return 1;
  }

  // Listen for incoming client connections
  while (1) {
    // Accept a client connection
    client_socket = accept_client_connection(server_socket);
    if (client_socket == -1) {
      perror("Error accepting client connection");
      continue;
    }

    // Handle the client connection
    handle_client_connection(client_socket);

    // Close the client socket
    close_socket(client_socket);
  }

  // Close the server socket
  close_socket(server_socket);

  return 0;
}

int create_server_socket(int port) {
  int server_socket;
  struct sockaddr_in server_address;

  // Create the server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    return -1;
  }

  // Set the server address
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(port);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind the server socket to the address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    return -1;
  }

  // Listen for incoming client connections
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    return -1;
  }

  return server_socket;
}

int accept_client_connection(int server_socket) {
  int client_socket;
  struct sockaddr_in client_address;
  socklen_t client_address_length;

  // Accept a client connection
  client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
  if (client_socket == -1) {
    return -1;
  }

  return client_socket;
}

void handle_client_connection(int client_socket) {
  char buffer[1024];
  int bytes_received;

  // Receive data from the client
  while ((bytes_received = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
    // Echo the data back to the client
    send(client_socket, buffer, bytes_received, 0);
  }

  if (bytes_received == -1) {
    perror("Error receiving data from client");
  }
}

void close_socket(int socket) {
  if (close(socket) == -1) {
    perror("Error closing socket");
  }
}