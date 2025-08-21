//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

int main() {
  int server_socket, client_socket, opt = 1;
  struct sockaddr_in server_address, client_address;
  int addrlen = sizeof(client_address);
  int pid;

  // Create a new socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Couldn't create a socket");
    return -1;
  }

  // Set socket options
  if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("Couldn't set socket options");
    return -1;
  }

  // Set server address
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Couldn't bind the socket");
    return -1;
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CONNECTIONS) < 0) {
    perror("Couldn't listen for incoming connections");
    return -1;
  }

  printf("Server is now listening on port %d\n", PORT);

  // Main loop: accept connections and handle them
  while (1) {
    // Accept an incoming connection
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen);
    if (client_socket < 0) {
      perror("Couldn't accept an incoming connection");
      continue;
    }

    // Fork a new process to handle the connection
    pid = fork();

    // If child process
    if (pid == 0) {
      // Close the server socket in the child process
      close(server_socket);

      // Handle the client connection in the child process
      handle_client(client_socket);

      // Close the client socket in the child process
      close(client_socket);

      // Exit the child process
      exit(0);
    }

    // If parent process
    else if (pid > 0) {
      // Close the client socket in the parent process
      close(client_socket);
    }

    // If fork failed
    else {
      perror("Couldn't fork a new process");
      continue;
    }
  }

  // Close the server socket
  close(server_socket);

  return 0;
}

void handle_client(int client_socket) {
  char buffer[1024];
  int bytes_received;

  // Read the request from the client
  bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
  if (bytes_received < 0) {
    perror("Couldn't read the request from the client");
    return;
  }

  // Parse the request
  char *method = strtok(buffer, " ");
  char *path = strtok(NULL, " ");
  char *http_version = strtok(NULL, "\r\n");

  // Handle GET requests
  if (strcmp(method, "GET") == 0) {
    // Create the response
    char response[] = "HTTP/1.1 200 OK\r\n"
                       "Content-Type: text/html\r\n"
                       "\r\n"
                       "<html>"
                       "<head>"
                       "<title>Simple Web Server</title>"
                       "</head>"
                       "<body>"
                       "<h1>Hello, world!</h1>"
                       "</body>"
                       "</html>";

    // Send the response to the client
    send(client_socket, response, strlen(response), 0);
  }

  // Handle other requests
  else {
    // Create the response
    char response[] = "HTTP/1.1 404 Not Found\r\n"
                       "Content-Type: text/html\r\n"
                       "\r\n"
                       "<html>"
                       "<head>"
                       "<title>404 Not Found</title>"
                       "</head>"
                       "<body>"
                       "<h1>404 Not Found</h1>"
                       "</body>"
                       "</html>";

    // Send the response to the client
    send(client_socket, response, strlen(response), 0);
  }
}