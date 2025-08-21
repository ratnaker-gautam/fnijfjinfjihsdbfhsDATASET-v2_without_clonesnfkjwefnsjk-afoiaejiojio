//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h> 
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9000
#define MAX_CLIENTS 10

// Define the client struct
typedef struct {
  int socket_fd;
  char username[256];
} Client;

// Create an array of clients
Client clients[MAX_CLIENTS];

// Initialize the server
void init_server() {
  // Create a socket
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  // Accept incoming connections
  while (1) {
    // Accept a new connection
    int client_fd = accept(server_fd, (struct sockaddr *) NULL, NULL);
    if (client_fd < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Add the new client to the array of clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (clients[i].socket_fd == 0) {
        clients[i].socket_fd = client_fd;
        break;
      }
    }

    // Send a welcome message to the new client
    char welcome_msg[] = "Welcome to the chat server!\n";
    send(client_fd, welcome_msg, strlen(welcome_msg), 0);
  }
}

// Handle incoming messages
void handle_messages() {
  while (1) {
    // Check for incoming messages from all clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (clients[i].socket_fd != 0) {
        // Receive a message from the client
        char buffer[256];
        int bytes_received = recv(clients[i].socket_fd, buffer, sizeof(buffer), 0);

        // Check if the client has disconnected
        if (bytes_received == 0) {
          // Remove the client from the array of clients
          clients[i].socket_fd = 0;
          continue;
        }

        // Process the message
        char message[256];
        sprintf(message, "%s: %s", clients[i].username, buffer);

        // Broadcast the message to all clients
        for (int j = 0; j < MAX_CLIENTS; j++) {
          if (clients[j].socket_fd != 0 && clients[j].socket_fd != clients[i].socket_fd) {
            send(clients[j].socket_fd, message, strlen(message), 0);
          }
        }
      }
    }
  }
}

// Main function
int main() {
  // Initialize the server
  init_server();

  // Handle incoming messages
  handle_messages();

  return 0;
}