//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netinet/in.h>

// Define the maximum size of the request buffer
#define REQUEST_BUFFER_SIZE 1024

// Define the maximum size of the response buffer
#define RESPONSE_BUFFER_SIZE 1024

// Define the port number to listen on
#define PORT_NUMBER 8080

// Main function
int main() {
  // Create a socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);

  // Check if the socket was created successfully
  if (server_socket == -1) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT_NUMBER);

  // Bind the socket to the server address
  int bind_result = bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address));

  // Check if the socket was bound successfully
  if (bind_result == -1) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  int listen_result = listen(server_socket, 10);

  // Check if the socket is listening successfully
  if (listen_result == -1) {
    perror("Error listening on socket");
    exit(1);
  }

  // Main loop
  while (1) {
    // Accept an incoming connection
    int client_socket = accept(server_socket, NULL, NULL);

    // Check if the connection was accepted successfully
    if (client_socket == -1) {
      perror("Error accepting connection");
      continue;
    }

    // Read the request from the client
    char request_buffer[REQUEST_BUFFER_SIZE];
    int request_length = read(client_socket, request_buffer, REQUEST_BUFFER_SIZE);

    // Check if the request was read successfully
    if (request_length == -1) {
      perror("Error reading request");
      close(client_socket);
      continue;
    }

    // Parse the request
    char* request_line = strtok(request_buffer, "\r\n");
    char* request_method = strtok(request_line, " ");
    char* request_path = strtok(NULL, " ");
    char* request_protocol = strtok(NULL, " ");

    // Check if the request is valid
    if (strcmp(request_method, "GET") != 0) {
      // Send a 405 Method Not Allowed response
      char response_buffer[RESPONSE_BUFFER_SIZE];
      sprintf(response_buffer, "HTTP/1.1 405 Method Not Allowed\r\n\r\n");
      int response_length = strlen(response_buffer);
      write(client_socket, response_buffer, response_length);
      close(client_socket);
      continue;
    }

    // Check if the request path is valid
    if (strcmp(request_path, "/") != 0 && strcmp(request_path, "/index.html") != 0) {
      // Send a 404 Not Found response
      char response_buffer[RESPONSE_BUFFER_SIZE];
      sprintf(response_buffer, "HTTP/1.1 404 Not Found\r\n\r\n");
      int response_length = strlen(response_buffer);
      write(client_socket, response_buffer, response_length);
      close(client_socket);
      continue;
    }

    // Send a 200 OK response
    char response_buffer[RESPONSE_BUFFER_SIZE];
    sprintf(response_buffer, "HTTP/1.1 200 OK\r\n\r\n");
    int response_length = strlen(response_buffer);
    write(client_socket, response_buffer, response_length);

    // Send the body of the response
    char body_buffer[] = "Hello, world!";
    int body_length = strlen(body_buffer);
    write(client_socket, body_buffer, body_length);

    // Close the connection
    close(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}