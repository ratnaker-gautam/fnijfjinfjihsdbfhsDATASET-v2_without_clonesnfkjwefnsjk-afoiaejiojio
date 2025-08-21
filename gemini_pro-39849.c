//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <netinet/in.h>

// Define the maximum buffer size for receiving data from the client.
#define MAX_BUFFER_SIZE 1024

// Define the port number for the server to listen on.
#define PORT 8080

// Main function to start the server.
int main() {
  // Create a socket for the server.
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);

  // If the socket could not be created, print an error message and exit.
  if (server_socket == -1) {
    perror("Error creating socket");
    exit(1);
  }

  // Define the server address.
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind the server socket to the server address.
  if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections on the server socket.
  if (listen(server_socket, 10) == -1) {
    perror("Error listening on socket");
    exit(1);
  }

  // Accept an incoming connection from a client.
  int client_socket = accept(server_socket, NULL, NULL);

  // If the client socket could not be created, print an error message and exit.
  if (client_socket == -1) {
    perror("Error accepting client connection");
    exit(1);
  }

  // Receive data from the client.
  char buffer[MAX_BUFFER_SIZE];

  while (1) {
    memset(buffer, 0, sizeof(buffer));
    int bytes_received = recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);

    // If the client has closed the connection, break out of the loop.
    if (bytes_received == 0) {
      break;
    }

    // Print the received data to the console.
    printf("%s", buffer);

    // Send data back to the client.
    char *message = "Hello from the server!";
    int bytes_sent = send(client_socket, message, strlen(message), 0);

    // If the data could not be sent, print an error message and exit.
    if (bytes_sent == -1) {
      perror("Error sending data to client");
      exit(1);
    }
  }

  // Close the client socket.
  close(client_socket);

  // Close the server socket.
  close(server_socket);

  return 0;
}