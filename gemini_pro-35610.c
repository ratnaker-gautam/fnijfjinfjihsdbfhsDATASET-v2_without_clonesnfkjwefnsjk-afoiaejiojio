//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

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
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept an incoming connection
  int client_socket = accept(server_socket, NULL, NULL);
  if (client_socket == -1) {
    perror("accept");
    return EXIT_FAILURE;
  }

  // Send a message to the client
  char *message = "Hello, client!";
  if (send(client_socket, message, strlen(message), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive a message from the client
  char buffer[1024];
  if (recv(client_socket, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the message from the client
  printf("Message from client: %s\n", buffer);

  // Close the client socket
  if (close(client_socket) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  // Close the server socket
  if (close(server_socket) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}