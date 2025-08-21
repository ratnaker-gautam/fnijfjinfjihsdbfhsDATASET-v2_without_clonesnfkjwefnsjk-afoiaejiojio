//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Declare some constants
#define PORT 8080
#define MAX_CONNECTIONS 5
#define MAX_REQUEST_SIZE 1024

// Define the HTTP response codes
#define HTTP_OK 200
#define HTTP_NOT_FOUND 404
#define HTTP_INTERNAL_SERVER_ERROR 500

// Define the MIME types
#define MIME_HTML "text/html"
#define MIME_CSS "text/css"
#define MIME_JS "text/javascript"
#define MIME_GIF "image/gif"
#define MIME_JPEG "image/jpeg"
#define MIME_PNG "image/png"

// Create a socket and listen for connections
int main() {
  // Create a socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
    perror("Error setting socket options");
    return 1;
  }

  // Bind the socket to the port
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Error binding socket to port");
    return 1;
  }

  // Listen for connections
  if (listen(server_socket, MAX_CONNECTIONS) < 0) {
    perror("Error listening for connections");
    return 1;
  }

  // Accept connections and handle them in a loop
  while (1) {
    // Accept a connection
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
      perror("Error accepting connection");
      continue;
    }

    // Read the request
    char request[MAX_REQUEST_SIZE];
    int request_length = read(client_socket, request, MAX_REQUEST_SIZE);
    if (request_length < 0) {
      perror("Error reading request");
      close(client_socket);
      continue;
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *http_version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(http_version, "HTTP/1.1") != 0) {
      // Send a 400 Bad Request response
      char *response = "HTTP/1.1 400 Bad Request\r\n\r\n";
      write(client_socket, response, strlen(response));
      close(client_socket);
      continue;
    }

    // Get the MIME type of the file
    char *mime_type;
    if (strstr(path, ".html") != NULL) {
      mime_type = MIME_HTML;
    } else if (strstr(path, ".css") != NULL) {
      mime_type = MIME_CSS;
    } else if (strstr(path, ".js") != NULL) {
      mime_type = MIME_JS;
    } else if (strstr(path, ".gif") != NULL) {
      mime_type = MIME_GIF;
    } else if (strstr(path, ".jpeg") != NULL) {
      mime_type = MIME_JPEG;
    } else if (strstr(path, ".png") != NULL) {
      mime_type = MIME_PNG;
    } else {
      mime_type = MIME_HTML;
    }

    // Read the file
    char file_path[strlen(path) + 1];
    strcpy(file_path, ".");
    strcat(file_path, path);
    FILE *file = fopen(file_path, "r");
    if (file == NULL) {
      // Send a 404 Not Found response
      char *response = "HTTP/1.1 404 Not Found\r\n\r\n";
      write(client_socket, response, strlen(response));
      close(client_socket);
      continue;
    }

    // Send the response
    char *response_header = "HTTP/1.1 200 OK\r\nContent-Type: %s\r\n\r\n";
    char response[strlen(response_header) + strlen(mime_type) + 1];
    sprintf(response, response_header, mime_type);
    write(client_socket, response, strlen(response));

    char buffer[1024];
    while (fread(buffer, 1, 1024, file) > 0) {
      write(client_socket, buffer, 1024);
    }
    fclose(file);

    // Close the connection
    close(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}