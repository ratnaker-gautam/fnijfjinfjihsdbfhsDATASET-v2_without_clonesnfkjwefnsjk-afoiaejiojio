//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void serve_request(int sock) {
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in client;
  int client_fd;

  // Accept connection
  client_fd = accept(sock, (struct sockaddr *)&client, &client_len);

  // Read request line
  char request[1024];
  read(client_fd, request, 1024);

  // Print request line
  printf("Request: %s\n", request);

  // Recursively serve request
  serve_request(client_fd);

  // Close connection
  close(client_fd);
}

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);

  // Bind to port
  struct sockaddr_in server;
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);
  bind(sock, (struct sockaddr *)&server, sizeof(server));

  // Listen for connections
  listen(sock, 3);

  // Accept connection
  int client_sock = accept(sock, NULL, NULL);

  // Start recursive server
  serve_request(client_sock);

  // Close socket
  close(client_sock);

  return 0;
}