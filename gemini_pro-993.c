//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: Ada Lovelace
// A Chat Server in the Style of Ada Lovelace

// Declare the required headers
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Define the server's port number
#define PORT 8080

// Define the maximum number of clients
#define MAX_CLIENTS 10

// Define the maximum length of a message
#define MAX_MSG_LEN 1024

// Declare the global variables
int server_fd, client_fds[MAX_CLIENTS];
struct sockaddr_in server_addr, client_addr;
char buffer[MAX_MSG_LEN];
int addrlen = sizeof(client_addr);

// Function to handle a new client connection
void handle_new_client(int client_fd) {
  // Read the client's greeting
  read(client_fd, buffer, MAX_MSG_LEN);

  // Send a welcome message to the client
  sprintf(buffer, "Welcome to the chat server, %s!", buffer);
  write(client_fd, buffer, strlen(buffer));

  // Add the client to the list of clients
  client_fds[client_fd] = client_fd;
}

// Function to handle a client's message
void handle_client_message(int client_fd) {
  // Read the client's message
  read(client_fd, buffer, MAX_MSG_LEN);

  // Send the message to all other clients
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (client_fds[i] != client_fd && client_fds[i] != -1) {
      write(client_fds[i], buffer, strlen(buffer));
    }
  }
}

// Function to remove a client from the list of clients
void remove_client(int client_fd) {
  // Close the client's socket
  close(client_fd);

  // Remove the client from the list of clients
  client_fds[client_fd] = -1;
}

// Main function
int main() {
  // Create a new socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);

  // Set the socket options
  int opt = 1;
  setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

  // Bind the socket to the port
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);
  bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // Listen for incoming connections
  listen(server_fd, MAX_CLIENTS);

  // Initialize the list of clients
  for (int i = 0; i < MAX_CLIENTS; i++) {
    client_fds[i] = -1;
  }

  // Main loop
  while (1) {
    // Accept a new connection
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);

    // Handle the new client connection
    handle_new_client(client_fd);

    // Main loop for handling client messages
    while (1) {
      // Check for incoming messages from the client
      fd_set read_fds;
      FD_ZERO(&read_fds);
      FD_SET(client_fd, &read_fds);
      int activity = select(client_fd + 1, &read_fds, NULL, NULL, NULL);

      // Handle the client's message
      if (activity > 0 && FD_ISSET(client_fd, &read_fds)) {
        handle_client_message(client_fd);
      }

      // Check if the client has disconnected
      if (activity == 0) {
        remove_client(client_fd);
        break;
      }
    }
  }

  // Close the server socket
  close(server_fd);

  return 0;
}