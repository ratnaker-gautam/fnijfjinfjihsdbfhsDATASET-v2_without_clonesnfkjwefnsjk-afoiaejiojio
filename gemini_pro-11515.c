//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;
  char buffer[1024];
  int n;

  // Create a socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = inet_addr("0.0.0.0");

  // Bind socket to address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for connections
  if (listen(server_fd, 5) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  // Accept connections
  while (1) {
    client_addr_len = sizeof(client_addr);
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_fd < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Read request
    n = read(client_fd, buffer, sizeof(buffer));
    if (n < 0) {
      perror("Error reading request");
      close(client_fd);
      continue;
    }

    // Parse request
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if request is valid
    if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
      // Send error response
      char *error_response = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
      write(client_fd, error_response, strlen(error_response));
      close(client_fd);
      continue;
    }

    // Send response
    char *response_body = "Hello, world!";
    char *response_header = "HTTP/1.1 200 OK\r\nContent-Length: %d\r\nContent-Type: text/plain\r\n\r\n";
    char response[1024];
    sprintf(response, response_header, strlen(response_body));
    strcat(response, response_body);
    write(client_fd, response, strlen(response));

    // Close connection
    close(client_fd);
  }

  // Close server socket
  close(server_fd);

  return 0;
}