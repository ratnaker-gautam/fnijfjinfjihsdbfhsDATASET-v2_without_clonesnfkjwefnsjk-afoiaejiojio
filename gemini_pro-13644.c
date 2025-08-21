//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number
#define PORT 8080

// Define the maximum number of connections
#define MAX_CONNECTIONS 10

// Define the maximum size of the request buffer
#define MAX_REQUEST_SIZE 1024

// Create the socket
int create_socket() {
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }
  return sockfd;
}

// Bind the socket to the port
void bind_socket(int sockfd, int port) {
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }
}

// Listen for connections
void listen_socket(int sockfd) {
  if (listen(sockfd, MAX_CONNECTIONS) == -1) {
    perror("listen");
    exit(1);
  }
}

// Accept a connection
int accept_connection(int sockfd) {
  struct sockaddr_in addr;
  socklen_t addrlen = sizeof(addr);
  int connfd = accept(sockfd, (struct sockaddr *)&addr, &addrlen);
  if (connfd == -1) {
    perror("accept");
    exit(1);
  }
  return connfd;
}

// Handle a request
void handle_request(int connfd) {
  char request[MAX_REQUEST_SIZE];
  int n = read(connfd, request, MAX_REQUEST_SIZE);
  if (n == -1) {
    perror("read");
    exit(1);
  }

  // Parse the request
  char *method = strtok(request, " ");
  char *path = strtok(NULL, " ");
  char *version = strtok(NULL, "\r\n");

  // Check if the method is supported
  if (strcmp(method, "GET") != 0) {
    send(connfd, "HTTP/1.1 405 Method Not Allowed\r\n\r\n", 31, 0);
    close(connfd);
    return;
  }

  // Check if the path is valid
  if (strcmp(path, "/") != 0) {
    send(connfd, "HTTP/1.1 404 Not Found\r\n\r\n", 26, 0);
    close(connfd);
    return;
  }

  // Send the response
  send(connfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>", 93, 0);
  close(connfd);
}

// Main function
int main() {
  // Create the socket
  int sockfd = create_socket();

  // Bind the socket to the port
  bind_socket(sockfd, PORT);

  // Listen for connections
  listen_socket(sockfd);

  while (1) {
    // Accept a connection
    int connfd = accept_connection(sockfd);

    // Handle the request
    handle_request(connfd);
  }

  // Close the socket
  close(sockfd);

  return 0;
}