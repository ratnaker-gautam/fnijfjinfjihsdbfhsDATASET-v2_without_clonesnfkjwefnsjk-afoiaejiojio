//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
  int server_fd, new_fd, opt = 1;
  struct sockaddr_in address;
  int addrlen = sizeof(address);
  char buffer[1024] = {0};
  char *message = "Greetings from the Wasteland!";

  // Create the server socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set the socket options
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt failed");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to an address and port
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(8080);
  if (bind(server_fd, (struct sockaddr *)&address, addrlen) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 10) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections
  while (1) {
    new_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
    if (new_fd < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Read the request from the client
    if (read(new_fd, buffer, 1024) < 0) {
      perror("read failed");
      exit(EXIT_FAILURE);
    }

    // Send the response to the client
    if (write(new_fd, message, strlen(message)) < 0) {
      perror("write failed");
      exit(EXIT_FAILURE);
    }

    // Close the connection
    close(new_fd);
  }

  // Close the server socket
  close(server_fd);

  return 0;
}