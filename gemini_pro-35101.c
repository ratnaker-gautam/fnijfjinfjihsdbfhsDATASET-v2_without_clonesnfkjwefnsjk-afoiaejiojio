//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFF_SIZE 2048

int main() {
  // Create a listening socket for incoming client connections
  int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_sock == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to a specific IP address and port
  struct sockaddr_in listen_addr;
  memset(&listen_addr, 0, sizeof(listen_addr));
  listen_addr.sin_family = AF_INET;
  listen_addr.sin_addr.s_addr = INADDR_ANY;
  listen_addr.sin_port = htons(8080);  // Listen on port 8080

  if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(listen_sock, 5) == -1) {  // Allow up to 5 pending connections
    perror("listen");
    return EXIT_FAILURE;
  }

  while (1) {
    // Accept an incoming connection from a client
    int client_sock = accept(listen_sock, NULL, NULL);
    if (client_sock == -1) {
      perror("accept");
      continue;
    }

    // Read the request from the client
    char request[BUFF_SIZE];
    int request_len = read(client_sock, request, BUFF_SIZE);
    if (request_len == -1) {
      perror("read");
      close(client_sock);
      continue;
    }

    // Extract the request method, path, and HTTP version from the request
    char method[BUFF_SIZE];
    char path[BUFF_SIZE];
    char version[BUFF_SIZE];
    sscanf(request, "%s %s %s", method, path, version);

    // Print out the request information for debugging purposes
    printf("Received request: %s %s %s\n", method, path, version);

    // Send a response to the client
    char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello world!";
    int response_len = strlen(response);
    if (write(client_sock, response, response_len) == -1) {
      perror("write");
      close(client_sock);
      continue;
    }

    // Close the client connection
    close(client_sock);
  }

  // Close the listening socket
  close(listen_sock);

  return EXIT_SUCCESS;
}