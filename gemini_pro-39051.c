//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9001
#define MAX_CLIENTS 10

// Create a socket for the server
int create_server_socket() {
  int server_socket;
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Error creating server socket");
    exit(1);
  }
  return server_socket;
}

// Bind the socket to the address and port
void bind_server_socket(int server_socket) {
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);
  if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
    perror("Error binding server socket");
    exit(1);
  }
}

// Listen for incoming connections
void listen_for_connections(int server_socket) {
  if (listen(server_socket, MAX_CLIENTS) < 0) {
    perror("Error listening for connections");
    exit(1);
  }
}

// Accept incoming connections
int accept_connection(int server_socket) {
  int client_socket;
  struct sockaddr_in client_address;
  socklen_t client_address_size;
  client_address_size = sizeof(client_address);
  client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_size);
  if (client_socket < 0) {
    perror("Error accepting connection");
    exit(1);
  }
  return client_socket;
}

// Send data to a client
void send_data(int client_socket, char *data, int data_length) {
  if (send(client_socket, data, data_length, 0) < 0) {
    perror("Error sending data");
    exit(1);
  }
}

// Receive data from a client
int receive_data(int client_socket, char *buffer, int buffer_size) {
  int received_bytes;
  received_bytes = recv(client_socket, buffer, buffer_size, 0);
  if (received_bytes < 0) {
    perror("Error receiving data");
    exit(1);
  }
  return received_bytes;
}

// Close a client socket
void close_client_socket(int client_socket) {
  if (close(client_socket) < 0) {
    perror("Error closing client socket");
    exit(1);
  }
}

// Close the server socket
void close_server_socket(int server_socket) {
  if (close(server_socket) < 0) {
    perror("Error closing server socket");
    exit(1);
  }
}

int main() {
  int server_socket, client_socket;
  char buffer[1024];
  int received_bytes;

  // Create the server socket
  server_socket = create_server_socket();

  // Bind the socket to the address and port
  bind_server_socket(server_socket);

  // Listen for incoming connections
  listen_for_connections(server_socket);

  // Accept incoming connections
  while (1) {
    client_socket = accept_connection(server_socket);

    // Receive data from the client
    received_bytes = receive_data(client_socket, buffer, sizeof(buffer));

    // Send data to the client
    send_data(client_socket, buffer, received_bytes);

    // Close the client socket
    close_client_socket(client_socket);
  }

  // Close the server socket
  close_server_socket(server_socket);

  return 0;
}