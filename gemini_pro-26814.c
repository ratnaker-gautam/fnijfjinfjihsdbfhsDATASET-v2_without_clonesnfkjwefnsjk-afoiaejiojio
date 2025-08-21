//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  // Create a socket file descriptor
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to the port
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept an incoming connection
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_sockfd == -1) {
    perror("accept");
    return EXIT_FAILURE;
  }

  // Read the HTTP request from the client
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  if (read(client_sockfd, buffer, sizeof(buffer)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Parse the HTTP request
  char *method = strtok(buffer, " ");
  char *path = strtok(NULL, " ");
  char *version = strtok(NULL, "\r\n");

  // Convert the path to a C string
  path[strlen(path) - 1] = '\0';

  // Generate the HTTP response
  char response[1024];
  memset(response, 0, sizeof(response));
  sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");

  // Send the HTTP response to the client
  if (write(client_sockfd, response, strlen(response)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Close the client socket file descriptor
  close(client_sockfd);

  // Close the socket file descriptor
  close(sockfd);

  return EXIT_SUCCESS;
}