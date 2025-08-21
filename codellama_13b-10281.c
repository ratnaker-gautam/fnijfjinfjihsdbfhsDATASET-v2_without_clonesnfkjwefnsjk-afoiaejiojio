//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: immersive
/*
 * Program: Immersive TCP/IP Programming Example
 * Author: [Your Name]
 * Date: [Today's Date]
 * Purpose: This program demonstrates a unique TCP/IP programming example in an immersive style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080 // Port number
#define MAX_CONNECTIONS 10 // Maximum number of connections
#define MAX_MESSAGE_LENGTH 1024 // Maximum message length

// Function prototypes
void handle_client(int client_socket);
void send_message(int client_socket, const char *message);

int main() {
  // Create a socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(PORT);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CONNECTIONS) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  printf("Server started on port %d\n", PORT);

  // Accept incoming connections
  while (1) {
    struct sockaddr_in client_address;
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, sizeof(client_address));
    if (client_socket < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Handle the client
    handle_client(client_socket);

    // Close the client socket
    close(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}

// Handle a client connection
void handle_client(int client_socket) {
  // Read the message from the client
  char message[MAX_MESSAGE_LENGTH];
  int bytes_read = recv(client_socket, message, sizeof(message), 0);
  if (bytes_read < 0) {
    perror("Error reading message from client");
    return;
  }

  // Print the message from the client
  printf("Received message from client: %s\n", message);

  // Send a message back to the client
  const char *response = "Hello, client!";
  send_message(client_socket, response);
}

// Send a message to a client
void send_message(int client_socket, const char *message) {
  // Send the message to the client
  int bytes_sent = send(client_socket, message, strlen(message), 0);
  if (bytes_sent < 0) {
    perror("Error sending message to client");
    return;
  }

  // Print the message sent to the client
  printf("Sent message to client: %s\n", message);
}