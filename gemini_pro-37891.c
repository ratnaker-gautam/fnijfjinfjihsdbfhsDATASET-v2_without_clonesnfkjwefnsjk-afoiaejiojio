//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the port number for the server
#define PORT 8080

// Main function
int main() {
  // Create a socket
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the server address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    close(server_fd);
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_fd, 5) == -1) {
    perror("listen");
    close(server_fd);
    return EXIT_FAILURE;
  }

  // Accept incoming connections
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_fd == -1) {
    perror("accept");
    close(server_fd);
    return EXIT_FAILURE;
  }

  // Receive data from the client
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  int bytes_received = recv(client_fd, buffer, sizeof(buffer), 0);
  if (bytes_received == -1) {
    perror("recv");
    close(client_fd);
    close(server_fd);
    return EXIT_FAILURE;
  }

  // Print the data received from the client
  printf("Received data from the client: %s\n", buffer);

  // Send data to the client
  char response[] = "Hello from the server!";
  if (send(client_fd, response, strlen(response), 0) == -1) {
    perror("send");
    close(client_fd);
    close(server_fd);
    return EXIT_FAILURE;
  }

  // Close the client socket
  close(client_fd);

  // Close the server socket
  close(server_fd);

  return EXIT_SUCCESS;
}