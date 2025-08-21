//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: mind-bending
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number for the server.
#define PORT 5000

// Define the maximum length of a message.
#define MAX_MESSAGE_LENGTH 1024

// Define the number of clients that can connect to the server.
#define MAX_CLIENTS 10

// Declare the server socket.
int server_socket;

// Declare the array of client sockets.
int client_sockets[MAX_CLIENTS];

// Declare the number of connected clients.
int num_connected_clients;

// Main function.
int main() {
  // Create the server socket.
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set the server socket to be reusable.
  int reuseaddr = 1;
  if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr)) == -1) {
    perror("setsockopt");
    return EXIT_FAILURE;
  }

  // Bind the server socket to the port.
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(PORT);
  server_address.sin_addr.s_addr = INADDR_ANY;
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections.
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept incoming connections.
  while (true) {
    // Accept a new connection.
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Add the client socket to the array of client sockets.
    client_sockets[num_connected_clients] = client_socket;
    num_connected_clients++;

    // Send a welcome message to the client.
    char welcome_message[] = "Welcome to the server!\n";
    if (send(client_socket, welcome_message, strlen(welcome_message), 0) == -1) {
      perror("send");
      continue;
    }

    // Receive messages from the client.
    while (true) {
      // Receive a message from the client.
      char message[MAX_MESSAGE_LENGTH];
      int message_length = recv(client_socket, message, MAX_MESSAGE_LENGTH, 0);
      if (message_length == -1) {
        perror("recv");
        break;
      } else if (message_length == 0) {
        // The client has disconnected.
        break;
      }

      // Print the message to the server console.
      printf("Received message from client: %s\n", message);

      // Send the message back to the client.
      if (send(client_socket, message, message_length, 0) == -1) {
        perror("send");
        break;
      }
    }

    // Close the client socket.
    close(client_socket);

    // Remove the client socket from the array of client sockets.
    int i;
    for (i = 0; i < num_connected_clients; i++) {
      if (client_sockets[i] == client_socket) {
        client_sockets[i] = client_sockets[num_connected_clients - 1];
        num_connected_clients--;
        break;
      }
    }
  }

  // Close the server socket.
  close(server_socket);

  return EXIT_SUCCESS;
}