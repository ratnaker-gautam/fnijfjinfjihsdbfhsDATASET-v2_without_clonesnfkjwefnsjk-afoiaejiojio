//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: invasive
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

// Maximum size of a single HTTP request/response
#define MAX_HTTP_SIZE 1024 * 1024

// HTTP status codes
#define HTTP_OK 200
#define HTTP_BAD_REQUEST 400
#define HTTP_NOT_FOUND 404
#define HTTP_INTERNAL_SERVER_ERROR 500

// Port number to listen on
#define PORT 8080

// Select timeout
#define SELECT_TIMEOUT 10

// Server address
#define SERVER_ADDRESS "127.0.0.1"

// Server port
#define SERVER_PORT 80

// Handle an incoming HTTP request
static void handle_request(int client_socket) {
  // Read the HTTP request
  char request[MAX_HTTP_SIZE];
  ssize_t request_length = recv(client_socket, request, sizeof(request), 0);
  if (request_length == -1) {
    perror("recv");
    exit(1);
  }

  // Parse the HTTP request
  char *method = strtok(request, " ");
  char *path = strtok(NULL, " ");
  char *version = strtok(NULL, "\r\n");

  // Check if the HTTP request is valid
  if (strcmp(method, "GET") != 0) {
    // Send a 400 Bad Request response
    char response[MAX_HTTP_SIZE];
    snprintf(response, sizeof(response), "HTTP/1.1 %d Bad Request\r\n\r\n", HTTP_BAD_REQUEST);
    send(client_socket, response, strlen(response), 0);
    close(client_socket);
    return;
  }

  // Send the HTTP request to the server
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    exit(1);
  }

  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(SERVER_PORT);
  inet_pton(AF_INET, SERVER_ADDRESS, &server_address.sin_addr);

  if (connect(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("connect");
    exit(1);
  }

  send(server_socket, request, request_length, 0);

  // Read the HTTP response from the server
  char response[MAX_HTTP_SIZE];
  ssize_t response_length = recv(server_socket, response, sizeof(response), 0);
  if (response_length == -1) {
    perror("recv");
    exit(1);
  }

  // Send the HTTP response to the client
  send(client_socket, response, response_length, 0);

  close(client_socket);
  close(server_socket);
}

// Main function
int main(int argc, char **argv) {
  // Create a listening socket
  int listen_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_socket == -1) {
    perror("socket");
    exit(1);
  }

  // Set the listening socket to be non-blocking
  int flags = fcntl(listen_socket, F_GETFL, 0);
  if (flags == -1) {
    perror("fcntl");
    exit(1);
  }
  flags |= O_NONBLOCK;
  if (fcntl(listen_socket, F_SETFL, flags) == -1) {
    perror("fcntl");
    exit(1);
  }

  // Bind the listening socket to the port
  struct sockaddr_in listen_address;
  memset(&listen_address, 0, sizeof(listen_address));
  listen_address.sin_family = AF_INET;
  listen_address.sin_port = htons(PORT);
  listen_address.sin_addr.s_addr = INADDR_ANY;
  if (bind(listen_socket, (struct sockaddr *)&listen_address, sizeof(listen_address)) == -1) {
    perror("bind");
    exit(1);
  }

  // Start listening for incoming connections
  if (listen(listen_socket, 5) == -1) {
    perror("listen");
    exit(1);
  }

  // Main loop
  while (1) {
    // Select on the listening socket
    fd_set read_set;
    FD_ZERO(&read_set);
    FD_SET(listen_socket, &read_set);
    struct timeval timeout;
    timeout.tv_sec = SELECT_TIMEOUT;
    timeout.tv_usec = 0;
    int select_result = select(listen_socket + 1, &read_set, NULL, NULL, &timeout);
    if (select_result == -1) {
      perror("select");
      exit(1);
    }

    // Handle any incoming connections
    if (FD_ISSET(listen_socket, &read_set)) {
      struct sockaddr_in client_address;
      socklen_t client_address_length = sizeof(client_address);
      int client_socket = accept(listen_socket, (struct sockaddr *)&client_address, &client_address_length);
      if (client_socket == -1) {
        perror("accept");
        exit(1);
      }

      // Handle the incoming HTTP request
      handle_request(client_socket);
    }
  }

  // Close the listening socket
  close(listen_socket);

  return 0;
}