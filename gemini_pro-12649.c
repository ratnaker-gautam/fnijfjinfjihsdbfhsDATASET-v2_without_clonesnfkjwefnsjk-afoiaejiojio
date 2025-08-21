//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <signal.h>
#include <fcntl.h>

// Max number of client connections.
#define MAX_CLIENTS 10

// Max buffer size.
#define MAX_BUFFER 4096

// HTTP request methods.
#define GET "GET"
#define POST "POST"

// HTTP response codes.
#define OK "200 OK"
#define NOT_FOUND "404 Not Found"
#define BAD_REQUEST "400 Bad Request"

// Proxy server port.
#define PORT 8080

// Global variables.
int server_socket, client_sockets[MAX_CLIENTS];
fd_set readfds;

// Function to handle client connections.
void handle_client(int client_socket) {
  // Read the request from the client.
  char buffer[MAX_BUFFER];
  int bytes_read = recv(client_socket, buffer, MAX_BUFFER, 0);
  if (bytes_read <= 0) {
    perror("recv");
    close(client_socket);
    return;
  }

  // Parse the request.
  char *method = strtok(buffer, " ");
  char *path = strtok(NULL, " ");
  char *http_version = strtok(NULL, "\r\n");

  // Check if the request is valid.
  if (strcmp(method, GET) != 0 && strcmp(method, POST) != 0) {
    send_response(client_socket, BAD_REQUEST, "Invalid request method.");
    close(client_socket);
    return;
  }

  if (path == NULL || strlen(path) == 0) {
    send_response(client_socket, BAD_REQUEST, "Invalid request path.");
    close(client_socket);
    return;
  }

  if (http_version == NULL || strlen(http_version) == 0) {
    send_response(client_socket, BAD_REQUEST, "Invalid HTTP version.");
    close(client_socket);
    return;
  }

  // Connect to the remote server.
  int remote_socket = connect_to_remote_server(path);
  if (remote_socket == -1) {
    send_response(client_socket, NOT_FOUND, "Could not connect to remote server.");
    close(client_socket);
    return;
  }

  // Send the request to the remote server.
  send(remote_socket, buffer, bytes_read, 0);

  // Read the response from the remote server.
  char response_buffer[MAX_BUFFER];
  int response_bytes_read = recv(remote_socket, response_buffer, MAX_BUFFER, 0);
  if (response_bytes_read <= 0) {
    perror("recv");
    close(client_socket);
    close(remote_socket);
    return;
  }

  // Send the response to the client.
  send(client_socket, response_buffer, response_bytes_read, 0);

  // Close the client and remote sockets.
  close(client_socket);
  close(remote_socket);
}

// Function to send a response to the client.
void send_response(int client_socket, char *status_code, char *message) {
  char response[MAX_BUFFER];
  sprintf(response, "HTTP/1.1 %s\r\nContent-Type: text/plain\r\nContent-Length: %d\r\n\r\n%s", status_code, strlen(message), message);
  send(client_socket, response, strlen(response), 0);
}

// Function to connect to the remote server.
int connect_to_remote_server(char *path) {
  // Parse the path.
  char *hostname = strtok(path, "/");
  char *port = strtok(NULL, "/");

  // Get the IP address of the hostname.
  struct hostent *host = gethostbyname(hostname);
  if (host == NULL) {
    perror("gethostbyname");
    return -1;
  }

  // Create a socket.
  int remote_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (remote_socket == -1) {
    perror("socket");
    return -1;
  }

  // Connect to the remote server.
  struct sockaddr_in remote_addr;
  remote_addr.sin_family = AF_INET;
  remote_addr.sin_port = htons(atoi(port));
  remote_addr.sin_addr = *(struct in_addr *)host->h_addr;
  if (connect(remote_socket, (struct sockaddr *)&remote_addr, sizeof(remote_addr)) == -1) {
    perror("connect");
    close(remote_socket);
    return -1;
  }

  return remote_socket;
}

// Main function.
int main() {
  // Create a socket.
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return 1;
  }

  // Set the socket to non-blocking.
  fcntl(server_socket, F_SETFL, O_NONBLOCK);

  // Bind the socket to the port.
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    close(server_socket);
    return 1;
  }

  // Listen for connections.
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("listen");
    close(server_socket);
    return 1;
  }

  // Initialize the file descriptor set.
  FD_ZERO(&readfds);
  FD_SET(server_socket, &readfds);

  // Main loop.
  while (1) {
    // Wait for a client to connect.
    fd_set tmp_readfds = readfds;
    int nfds = select(server_socket + 1, &tmp_readfds, NULL, NULL, NULL);
    if (nfds == -1) {
      perror("select");
      break;
    }

    // Accept the connection.
    if (FD_ISSET(server_socket, &tmp_readfds)) {
      int client_socket = accept(server_socket, NULL, NULL);
      if (client_socket == -1) {
        perror("accept");
        continue;
      }

      // Add the client socket to the file descriptor set.
      FD_SET(client_socket, &readfds);

      // Handle the client connection.
      handle_client(client_socket);
    }

    // Handle client connections.
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (client_sockets[i] != -1) {
        if (FD_ISSET(client_sockets[i], &tmp_readfds)) {
          handle_client(client_sockets[i]);
        }
      }
    }
  }

  // Close the server socket.
  close(server_socket);

  return 0;
}