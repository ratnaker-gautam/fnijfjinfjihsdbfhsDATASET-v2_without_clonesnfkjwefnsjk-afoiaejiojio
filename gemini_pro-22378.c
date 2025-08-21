//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define MAX_CONNECTIONS 10
#define MAX_REQUEST_SIZE 1024
#define MAX_RESPONSE_SIZE 1024

struct client {
  int sockfd;
  struct sockaddr_in addr;
  char request[MAX_REQUEST_SIZE];
  char response[MAX_RESPONSE_SIZE];
  int request_len;
  int response_len;
};

int main() {
  int server_sockfd, client_sockfd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;
  char request[MAX_REQUEST_SIZE], response[MAX_RESPONSE_SIZE];
  int request_len, response_len;

  // Create server socket
  server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sockfd == -1) {
    perror("socket");
    return 1;
  }

  // Set server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  // Bind server socket to address
  if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    return 1;
  }

  // Listen for incoming connections
  if (listen(server_sockfd, MAX_CONNECTIONS) == -1) {
    perror("listen");
    return 1;
  }

  // Accept incoming connections and handle them in a loop
  while (1) {
    // Accept a new connection
    client_addr_len = sizeof(client_addr);
    client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
      perror("accept");
      continue;
    }

    // Read request from client
    request_len = read(client_sockfd, request, MAX_REQUEST_SIZE - 1);
    if (request_len == -1) {
      perror("read");
      close(client_sockfd);
      continue;
    }
    request[request_len] = '\0';

    // Parse request and generate response
    response_len = snprintf(response, MAX_RESPONSE_SIZE, "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<html><body><h1>Hello, world!</h1></body></html>\n");

    // Write response to client
    if (write(client_sockfd, response, response_len) == -1) {
      perror("write");
      close(client_sockfd);
      continue;
    }

    // Close client socket
    close(client_sockfd);
  }

  // Close server socket
  close(server_sockfd);

  return 0;
}