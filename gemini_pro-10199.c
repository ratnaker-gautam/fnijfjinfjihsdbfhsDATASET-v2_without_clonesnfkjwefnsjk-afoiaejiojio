//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number for the server
#define PORT 8080

// Define the maximum size of the buffer for receiving data from the client
#define MAX_BUFFER_SIZE 1024

// Create a socket for the server
int create_server_socket() {
  int server_socket;

  // Create a socket for the server
  server_socket = socket(AF_INET, SOCK_STREAM, 0);

  if (server_socket == -1) {
    perror("Error creating server socket");
    exit(1);
  }

  return server_socket;
}

// Bind the server socket to the port number
void bind_server_socket(int server_socket) {
  struct sockaddr_in server_address;

  // Initialize the server address structure
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(PORT);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind the server socket to the port number
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("Error binding server socket to port");
    exit(1);
  }
}

// Listen for incoming connections on the server socket
void listen_for_connections(int server_socket) {
  // Listen for incoming connections on the server socket
  if (listen(server_socket, 5) == -1) {
    perror("Error listening for connections on server socket");
    exit(1);
  }
}

// Accept an incoming connection on the server socket
int accept_connection(int server_socket) {
  int client_socket;
  struct sockaddr_in client_address;
  socklen_t client_address_size;

  // Accept an incoming connection on the server socket
  client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_size);

  if (client_socket == -1) {
    perror("Error accepting connection on server socket");
    exit(1);
  }

  return client_socket;
}

// Receive data from the client
int receive_data(int client_socket, char *buffer) {
  int bytes_received;

  // Receive data from the client
  bytes_received = recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);

  if (bytes_received == -1) {
    perror("Error receiving data from client");
    exit(1);
  }

  return bytes_received;
}

// Send data to the client
int send_data(int client_socket, char *buffer) {
  int bytes_sent;

  // Send data to the client
  bytes_sent = send(client_socket, buffer, strlen(buffer), 0);

  if (bytes_sent == -1) {
    perror("Error sending data to client");
    exit(1);
  }

  return bytes_sent;
}

// Close the client socket
void close_client_socket(int client_socket) {
  // Close the client socket
  if (close(client_socket) == -1) {
    perror("Error closing client socket");
    exit(1);
  }
}

// Close the server socket
void close_server_socket(int server_socket) {
  // Close the server socket
  if (close(server_socket) == -1) {
    perror("Error closing server socket");
    exit(1);
  }
}

// Main function
int main() {
  int server_socket, client_socket;
  char buffer[MAX_BUFFER_SIZE];
  int bytes_received;

  // Create a server socket
  server_socket = create_server_socket();

  // Bind the server socket to the port number
  bind_server_socket(server_socket);

  // Listen for incoming connections on the server socket
  listen_for_connections(server_socket);

  while (1) {
    // Accept an incoming connection on the server socket
    client_socket = accept_connection(server_socket);

    // Receive data from the client
    bytes_received = receive_data(client_socket, buffer);

    // Send data to the client
    send_data(client_socket, buffer);

    // Close the client socket
    close_client_socket(client_socket);
  }

  // Close the server socket
  close_server_socket(server_socket);

  return 0;
}