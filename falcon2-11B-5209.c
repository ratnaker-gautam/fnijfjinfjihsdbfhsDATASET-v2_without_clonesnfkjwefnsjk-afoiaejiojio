//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main(int argc, char **argv) {
  int server_socket, conn_socket, len;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  // Create a socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server socket
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  listen(server_socket, 5);
  printf("Server listening on port 8080...\n");

  // Accept incoming connections
  conn_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&len);
  if (conn_socket < 0) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

  // Read the HTTP request
  len = read(conn_socket, buffer, sizeof(buffer));
  if (len <= 0) {
    perror("read");
    exit(EXIT_FAILURE);
  }

  // Process the HTTP request and send a response
  if (strcmp(buffer, "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n") == 0) {
    // Serve a simple HTML file
    write(conn_socket, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n", 57);
    write(conn_socket, "<html><head><title>Hello, World!</title></head><body><h1>Hello, World!</h1></body></html>", 107);
  } else {
    // Send a 404 Not Found response
    write(conn_socket, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n", 58);
    write(conn_socket, "<html><head><title>404 Not Found</title></head><body><h1>404 Not Found</h1></body></html>", 94);
  }

  // Close the connection
  close(conn_socket);

  return 0;
}