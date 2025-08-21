//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Main function
int main() {
  // Create a socket
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the port
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 10) == -1) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // Accept incoming connections
    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd == -1) {
      perror("Accept failed");
      continue;
    }

    // Read the HTTP request from the client
    char request[1024];
    int n = read(client_fd, request, sizeof(request));
    if (n == 0) {
      // Client closed the connection
      close(client_fd);
      continue;
    } else if (n == -1) {
      perror("Read failed");
      close(client_fd);
      continue;
    }

    // Parse the HTTP request and extract the requested resource
    char *resource = strtok(request, " ");
    resource = strtok(NULL, " ");

    // Generate the HTTP response
    char response[1024];
    if (strcmp(resource, "/") == 0) {
      // Root resource
      sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Welcome to my website!</h1>");
    } else {
      // Not found
      sprintf(response, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<h1>404 Not Found</h1>");
    }

    // Send the HTTP response to the client
    write(client_fd, response, strlen(response));

    // Close the client connection
    close(client_fd);
  }

  // Close the server socket
  close(server_fd);

  return 0;
}