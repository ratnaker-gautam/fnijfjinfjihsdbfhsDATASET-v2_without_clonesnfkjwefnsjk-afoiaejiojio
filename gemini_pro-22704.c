//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  // Create a socket for the server.
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("socket");
    return -1;
  }

  // Set up the server address and port.
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the server address and port.
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("bind");
    return -1;
  }

  // Listen for incoming connections on the socket.
  if (listen(server_socket, 5) < 0) {
    perror("listen");
    return -1;
  }

  // Accept incoming connections on the socket.
  while (1) {
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket < 0) {
      perror("accept");
      continue;
    }

    // Read the HTTP request from the client.
    char request[1024];
    int request_length = read(client_socket, request, sizeof(request));
    if (request_length < 0) {
      perror("read");
      close(client_socket);
      continue;
    }

    // Parse the HTTP request.
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Create the HTTP response.
    char response[1024];
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, World!</h1>");

    // Send the HTTP response to the client.
    int response_length = strlen(response);
    if (write(client_socket, response, response_length) < 0) {
      perror("write");
      close(client_socket);
      continue;
    }

    // Close the client socket.
    close(client_socket);
  }

  // Close the server socket.
  close(server_socket);

  return 0;
}