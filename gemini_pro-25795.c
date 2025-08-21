//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>

int main() {
  struct sockaddr_in server_addr, client_addr;
  int server_sockfd, new_sockfd, client_len;
  char buffer[256];

  // Create a socket for the server
  server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set the server address and port number
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the server address
  if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_sockfd, 5) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  // Accept incoming connections and handle them in a loop
  while (1) {
    client_len = sizeof(client_addr);

    // Accept a new connection
    new_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (new_sockfd < 0) {
      perror("Error accepting connection");
      exit(1);
    }

    // Read the data from the client
    if (recv(new_sockfd, buffer, sizeof(buffer), 0) < 0) {
      perror("Error reading from client");
      exit(1);
    }

    // Check if the data is a valid HTTP request
    if (strncmp(buffer, "GET /", 5) == 0) {
      // Send a response back to the client
      if (send(new_sockfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body>Hello, world!</body></html>", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body>Hello, world!</body></html>"), 0) < 0) {
        perror("Error sending response to client");
        exit(1);
      }
    } else {
      // Send a 404 error response back to the client
      if (send(new_sockfd, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><body><h1>404 Not Found</h1></body></html>", strlen("HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><body><h1>404 Not Found</h1></body></html>"), 0) < 0) {
        perror("Error sending response to client");
        exit(1);
      }
    }

    // Close the connection with the client
    close(new_sockfd);
  }

  // Close the server socket
  close(server_sockfd);

  return 0;
}