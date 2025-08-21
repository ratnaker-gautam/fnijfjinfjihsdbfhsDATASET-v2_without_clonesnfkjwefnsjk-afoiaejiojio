//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum number of clients that can be connected to the server at any given time.
#define MAX_CLIENTS 10

// Define the size of the buffer that will be used to receive data from clients.
#define BUFFER_SIZE 1024

// Define the port number that the server will listen on.
#define PORT_NUMBER 8080

// Create a socket that will be used to listen for incoming connections from clients.
int create_listener_socket() {
  int listener_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (listener_socket == -1) {
    perror("Error creating listener socket");
    exit(1);
  }

  // Set the socket options to allow the server to reuse the address and port if it is already in use.
  int reuse_addr = 1;
  if (setsockopt(listener_socket, SOL_SOCKET, SO_REUSEADDR, &reuse_addr, sizeof(reuse_addr)) == -1) {
    perror("Error setting socket options");
    exit(1);
  }

  // Bind the socket to the specified port number.
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT_NUMBER);
  if (bind(listener_socket, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
    perror("Error binding socket to port");
    exit(1);
  }

  // Listen for incoming connections from clients.
  if (listen(listener_socket, MAX_CLIENTS) == -1) {
    perror("Error listening for incoming connections");
    exit(1);
  }

  return listener_socket;
}

// Accept a connection from a client.
int accept_client(int listener_socket) {
  int client_socket = accept(listener_socket, NULL, NULL);
  if (client_socket == -1) {
    perror("Error accepting client connection");
    exit(1);
  }

  return client_socket;
}

// Receive data from a client.
int receive_data(int client_socket, char *buffer, int buffer_size) {
  int bytes_received = recv(client_socket, buffer, buffer_size, 0);
  if (bytes_received == -1) {
    perror("Error receiving data from client");
    exit(1);
  }

  return bytes_received;
}

// Send data to a client.
int send_data(int client_socket, char *buffer, int buffer_size) {
  int bytes_sent = send(client_socket, buffer, buffer_size, 0);
  if (bytes_sent == -1) {
    perror("Error sending data to client");
    exit(1);
  }

  return bytes_sent;
}

// Close a connection with a client.
void close_client(int client_socket) {
  close(client_socket);
}

// Start the server.
void start_server() {
  // Create a listener socket.
  int listener_socket = create_listener_socket();

  // Loop forever, accepting connections from clients and servicing their requests.
  while (1) {
    // Accept a connection from a client.
    int client_socket = accept_client(listener_socket);

    // Receive data from the client.
    char buffer[BUFFER_SIZE];
    int bytes_received = receive_data(client_socket, buffer, BUFFER_SIZE);

    // Send data back to the client.
    char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello, world!";
    int bytes_sent = send_data(client_socket, response, strlen(response));

    // Close the connection with the client.
    close_client(client_socket);
  }
}

// Main function.
int main() {
  // Start the server.
  start_server();

  return 0;
}