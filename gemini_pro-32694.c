//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Constants
#define PORT 8080
#define MAX_CLIENTS 10

// Structs
typedef struct {
  int socket;
  char username[256];
} client_t;

// Global variables
client_t clients[MAX_CLIENTS];
int num_clients = 0;

// Function declarations
void add_client(int socket, char *username);
void remove_client(int socket);
void broadcast_message(char *message);

// Main function
int main() {
  // Create a socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the server address
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(PORT);
  server_address.sin_addr.s_addr = htonl(INADDR_ANY);

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Main loop
  while (1) {
    // Accept incoming connections
    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Read the username from the client
    char username[256];
    if (recv(client_socket, username, sizeof(username), 0) == -1) {
      perror("recv");
      continue;
    }

    // Add the client to the list of clients
    add_client(client_socket, username);

    // Broadcast the new client's username to all other clients
    char message[256];
    snprintf(message, sizeof(message), "%s has joined the chat", username);
    broadcast_message(message);

    // Handle incoming messages from the client
    while (1) {
      // Read the message from the client
      char message[256];
      if (recv(client_socket, message, sizeof(message), 0) == -1) {
        perror("recv");
        break;
      }

      // If the message is empty, the client has disconnected
      if (strlen(message) == 0) {
        break;
      }

      // Broadcast the message to all other clients
      broadcast_message(message);
    }

    // Remove the client from the list of clients
    remove_client(client_socket);

    // Close the client socket
    close(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return EXIT_SUCCESS;
}

// Function to add a client to the list of clients
void add_client(int socket, char *username) {
  clients[num_clients].socket = socket;
  strcpy(clients[num_clients].username, username);
  num_clients++;
}

// Function to remove a client from the list of clients
void remove_client(int socket) {
  for (int i = 0; i < num_clients; i++) {
    if (clients[i].socket == socket) {
      for (int j = i + 1; j < num_clients; j++) {
        clients[j - 1] = clients[j];
      }
      num_clients--;
      break;
    }
  }
}

// Function to broadcast a message to all other clients
void broadcast_message(char *message) {
  for (int i = 0; i < num_clients; i++) {
    if (send(clients[i].socket, message, strlen(message), 0) == -1) {
      perror("send");
    }
  }
}