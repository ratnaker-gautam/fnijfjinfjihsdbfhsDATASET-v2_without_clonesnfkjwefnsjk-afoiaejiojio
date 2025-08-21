//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: immersive
/*
 * Chat Server Example Program
 *
 * This program allows multiple clients to connect to a chat server and send
 * messages to each other.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080 // Port number for the chat server
#define MAX_CONNECTIONS 5 // Maximum number of connections allowed
#define MAX_BUFFER_SIZE 1024 // Maximum buffer size for incoming messages

int main() {
  // Create a socket for the chat server
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Set the socket to allow multiple connections
  int enable = 1;
  if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(int)) < 0) {
    perror("setsockopt() failed");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to a local address and port
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);
  if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CONNECTIONS) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections
  int client_socket;
  while (1) {
    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
      perror("accept() failed");
      exit(EXIT_FAILURE);
    }

    // Handle the client connection
    handle_client(client_socket);

    // Close the client socket
    close(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return EXIT_SUCCESS;
}

void handle_client(int client_socket) {
  // Buffer for incoming messages
  char buffer[MAX_BUFFER_SIZE];

  // Send a welcome message to the client
  char* welcome_message = "Welcome to the chat server!";
  send(client_socket, welcome_message, strlen(welcome_message), 0);

  // Loop while the client is connected
  while (1) {
    // Receive a message from the client
    int bytes_received = recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
      break;
    }

    // Send the received message to all connected clients
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
      if (i != client_socket) {
        send(i, buffer, bytes_received, 0);
      }
    }
  }
}