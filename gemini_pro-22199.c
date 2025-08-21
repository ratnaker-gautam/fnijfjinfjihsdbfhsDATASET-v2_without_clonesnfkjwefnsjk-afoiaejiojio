//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Define the port number for the server
#define PORT 8080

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
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(server_fd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept incoming connections
  while (1) {
    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
      perror("accept");
      continue;
    }

    // Handle the client request
    char buffer[1024];
    int n = read(client_fd, buffer, sizeof(buffer));
    if (n == -1) {
      perror("read");
      close(client_fd);
      continue;
    }

    // Send the response to the client
    char *response = "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nHello, world!\n";
    if (write(client_fd, response, strlen(response)) == -1) {
      perror("write");
      close(client_fd);
      continue;
    }

    // Close the client connection
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  return EXIT_SUCCESS;
}