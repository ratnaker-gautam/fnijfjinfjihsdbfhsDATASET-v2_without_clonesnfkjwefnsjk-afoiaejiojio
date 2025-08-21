//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number for the server
#define PORT 8080

int main() {
  // Create a socket for the server
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Could not create socket");
    return -1;
  }

  // Set up the server address
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("Could not bind socket");
    return -1;
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) == -1) {
    perror("Could not listen for connections");
    return -1;
  }

  // Accept an incoming connection
  int client_socket = accept(server_socket, NULL, NULL);
  if (client_socket == -1) {
    perror("Could not accept connection");
    return -1;
  }

  // Receive data from the client
  char buffer[1024];
  int n = recv(client_socket, buffer, sizeof(buffer), 0);
  if (n == -1) {
    perror("Could not receive data");
    return -1;
  }

  // Print the data received from the client
  printf("Received data from client: %s\n", buffer);

  // Send data back to the client
  char *message = "Hello from the server!";
  n = send(client_socket, message, strlen(message), 0);
  if (n == -1) {
    perror("Could not send data");
    return -1;
  }

  // Close the client socket
  close(client_socket);

  // Close the server socket
  close(server_socket);

  return 0;
}