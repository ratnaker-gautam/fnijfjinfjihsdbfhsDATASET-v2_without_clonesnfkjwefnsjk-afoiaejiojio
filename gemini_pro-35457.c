//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

int main() {
  int server_socket, client_socket;
  struct sockaddr_in server_address, client_address;
  socklen_t client_address_size;
  int port_number = 8080;
  char request[1024], response[1024];

  // Create a server socket.
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the server socket to the port number.
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(port_number);
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for client connections.
  if (listen(server_socket, 5) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept a client connection.
  client_address_size = sizeof(client_address);
  client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_size);
  if (client_socket == -1) {
    perror("accept");
    exit(1);
  }

  // Read the client's request.
  if (recv(client_socket, request, sizeof(request), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Process the client's request.
  strcpy(response, "Hello, world!");

  // Send the response to the client.
  if (send(client_socket, response, strlen(response), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Close the client socket.
  close(client_socket);

  // Close the server socket.
  close(server_socket);

  return 0;
}