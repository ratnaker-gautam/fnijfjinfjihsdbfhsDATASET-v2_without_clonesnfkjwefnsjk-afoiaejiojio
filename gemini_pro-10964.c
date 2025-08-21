//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the maximum number of clients
#define MAX_CLIENTS 10

// Define the port number
#define PORT 8080

// Define the buffer size
#define BUFFER_SIZE 1024

// Main function
int main() {
  // Create a socket descriptor
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Error creating socket");
    return -1;
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("Error setting socket options");
    return -1;
  }

  // Bind the socket to the port
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);
  if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
    perror("Error binding socket");
    return -1;
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) < 0) {
    perror("Error listening for connections");
    return -1;
  }

  // Create an array of client sockets
  int client_sockets[MAX_CLIENTS];
  memset(client_sockets, 0, sizeof(client_sockets));

  // Accept incoming connections
  while (1) {
    // Accept a new connection
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Add the new client socket to the array
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (client_sockets[i] == 0) {
        client_sockets[i] = client_socket;
        break;
      }
    }

    // Send a welcome message to the client
    char *welcome_message = "Welcome to the server!\n";
    if (send(client_socket, welcome_message, strlen(welcome_message), 0) < 0) {
      perror("Error sending welcome message");
      close(client_socket);
      continue;
    }

    // Receive data from the client
    char buffer[BUFFER_SIZE];
    while (1) {
      memset(buffer, 0, sizeof(buffer));
      int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
      if (bytes_received < 0) {
        perror("Error receiving data");
        close(client_socket);
        break;
      } else if (bytes_received == 0) {
        // The client has closed the connection
        printf("Client has closed the connection\n");
        close(client_socket);
        break;
      }

      // Print the data received from the client
      printf("Received data from client: %s\n", buffer);

      // Send the data back to the client
      if (send(client_socket, buffer, bytes_received, 0) < 0) {
        perror("Error sending data");
        close(client_socket);
        break;
      }
    }
  }

  // Close the server socket
  close(server_socket);

  return 0;
}