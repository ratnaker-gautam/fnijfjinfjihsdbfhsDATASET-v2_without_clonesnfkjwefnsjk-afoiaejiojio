//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket for the server
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Could not create socket");
    return EXIT_FAILURE;
  }

  // Set up the server address
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(8080);

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1) {
    perror("Could not bind socket");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) == -1) {
    perror("Could not listen for connections");
    return EXIT_FAILURE;
  }

  // Accept an incoming connection
  int client_socket = accept(server_socket, NULL, NULL);
  if (client_socket == -1) {
    perror("Could not accept connection");
    return EXIT_FAILURE;
  }

  // Receive a message from the client
  char buffer[256];
  int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
  if (bytes_received == -1) {
    perror("Could not receive message");
    return EXIT_FAILURE;
  }

  // Print the message from the client
  puts("Message from client:");
  printf("%s", buffer);

  // Send a message to the client
  const char *response = "Hello from the server!";
  if (send(client_socket, response, strlen(response), 0) == -1) {
    perror("Could not send message");
    return EXIT_FAILURE;
  }

  // Close the client socket
  if (close(client_socket) == -1) {
    perror("Could not close client socket");
    return EXIT_FAILURE;
  }

  // Close the server socket
  if (close(server_socket) == -1) {
    perror("Could not close server socket");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}