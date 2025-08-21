//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define BUFFER_SIZE 4096

int main() {
  int client_fd, server_fd;
  struct sockaddr_in client_addr, server_addr;

  // Create a socket for the client
  if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket");
    exit(1);
  }

  // Set up the client address
  client_addr.sin_family = AF_INET;
  client_addr.sin_port = htons(PORT);
  client_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the client socket to the client address
  if (bind(client_fd, (struct sockaddr *)&client_addr, sizeof(client_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(client_fd, 5) == -1) {
    perror("listen");
    exit(1);
  }

  while (1) {
    // Accept an incoming connection
    if ((server_fd = accept(client_fd, (struct sockaddr *)&server_addr, &server_addr)) == -1) {
      perror("accept");
      exit(1);
    }

    // Create a buffer for the request
    char request[BUFFER_SIZE];

    // Read the request from the client
    if (read(server_fd, request, BUFFER_SIZE) == -1) {
      perror("read");
      exit(1);
    }

    // Parse the request
    char *host = strstr(request, "Host: ");
    if (host == NULL) {
      printf("Invalid request\n");
      continue;
    }
    host += strlen("Host: ");
    char *end_of_host = strchr(host, '\n');
    if (end_of_host == NULL) {
      printf("Invalid request\n");
      continue;
    }
    *end_of_host = '\0';

    char *path = strstr(request, "GET ");
    if (path == NULL) {
      printf("Invalid request\n");
      continue;
    }
    path += strlen("GET ");
    char *end_of_path = strchr(path, ' ');
    if (end_of_path == NULL) {
      printf("Invalid request\n");
      continue;
    }
    *end_of_path = '\0';

    // Connect to the server
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
      perror("socket");
      exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr(host);

    if (connect(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
      perror("connect");
      exit(1);
    }

    // Send the request to the server
    if (write(server_fd, request, strlen(request)) == -1) {
      perror("write");
      exit(1);
    }

    // Receive the response from the server
    char response[BUFFER_SIZE];
    if (read(server_fd, response, BUFFER_SIZE) == -1) {
      perror("read");
      exit(1);
    }

    // Send the response to the client
    if (write(client_fd, response, strlen(response)) == -1) {
      perror("write");
      exit(1);
    }

    // Close the server connection
    close(server_fd);
  }

  // Close the client connection
  close(client_fd);

  return 0;
}