//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int server_fd, new_socket, valread;
  struct sockaddr_in address;
  int addrlen = sizeof(address);

  // Creating socket file descriptor
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  // Binding the socket to the address
  if (bind(server_fd, (struct sockaddr *)&address, addrlen) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listening for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // Accept the incoming connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Read request from client
    char buffer[1024] = {0};
    valread = read(new_socket, buffer, 1024);
    if (valread < 0) {
      perror("read failed");
      exit(EXIT_FAILURE);
    }

    // Process request
    char *body = "<h1>Hello, World!</h1>";
    char *headers = "HTTP/1.1 200 OK\nContent-Type: text/html\nContent-Length: %d\n\n";
    int body_length = strlen(body);
    char *response = malloc(strlen(headers) + body_length);
    snprintf(response, strlen(headers) + body_length, headers, body_length);
    strcat(response, body);

    // Write response to client
    write(new_socket, response, strlen(response));
    free(response);

    // Closing the connected socket
    close(new_socket);
  }

  close(server_fd);

  return 0;
}