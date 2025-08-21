//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int server_socket, client_socket;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;
  int port_num = 5000;
  char buffer[1024];
  int n;

  // Create server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Error creating server socket");
    return -1;
  }

  // Set server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(port_num);

  // Bind server socket to address
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding server socket to address");
    return -1;
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) < 0) {
    perror("Error listening for incoming connections");
    return -1;
  }

  // Accept incoming connection
  client_addr_len = sizeof(client_addr);
  client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_socket < 0) {
    perror("Error accepting incoming connection");
    return -1;
  }

  // Send welcome message to client
  strcpy(buffer, "Welcome to the chat server!\n");
  n = send(client_socket, buffer, strlen(buffer), 0);
  if (n < 0) {
    perror("Error sending welcome message to client");
    return -1;
  }

  // Receive and print messages from client
  while (1) {
    memset(buffer, 0, sizeof(buffer));
    n = recv(client_socket, buffer, 1024, 0);
    if (n < 0) {
      perror("Error receiving message from client");
      break;
    } else if (n == 0) {
      printf("Client disconnected\n");
      break;
    }
    printf("Client: %s\n", buffer);
  }

  // Close client socket
  close(client_socket);

  // Close server socket
  close(server_socket);

  return 0;
}