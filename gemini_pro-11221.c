//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#define PORT 8080

int main() {
  int server_socket, client_socket;
  struct sockaddr_in server_address, client_address;
  int addrlen = sizeof(client_address);
  char buffer[1024];

  // Create a server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(PORT);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind the server socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for client connections
  if (listen(server_socket, 5) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // Accept a client connection
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen);
    if (client_socket == -1) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    // Read data from the client
    memset(buffer, 0, sizeof(buffer));
    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
      perror("recv");
      exit(EXIT_FAILURE);
    }

    // Process the data from the client
    char *message = "Hello from the server!";
    if (strcmp(buffer, "hello") == 0) {
      message = "Hello from the server!";
    } else if (strcmp(buffer, "goodbye") == 0) {
      message = "Goodbye from the server!";
    }

    // Send data to the client
    int bytes_sent = send(client_socket, message, strlen(message), 0);
    if (bytes_sent == -1) {
      perror("send");
      exit(EXIT_FAILURE);
    }

    // Close the client socket
    close(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}