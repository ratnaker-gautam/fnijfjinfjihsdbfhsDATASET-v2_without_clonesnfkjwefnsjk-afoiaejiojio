//Code Llama-13B DATASET v1.0 Category: Networking ; Style: beginner-friendly
// Networking example program in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

int main(int argc, char *argv[]) {
  int sockfd, new_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Setup server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind to the port
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sockfd, MAX_CONNECTIONS) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections
  while (1) {
    new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (new_fd < 0) {
      perror("accepting failed");
      exit(EXIT_FAILURE);
    }

    // Read data from the client
    int n = read(new_fd, buffer, 1024);
    if (n < 0) {
      perror("reading failed");
      exit(EXIT_FAILURE);
    }

    // Echo the data back to the client
    n = write(new_fd, buffer, n);
    if (n < 0) {
      perror("writing failed");
      exit(EXIT_FAILURE);
    }

    // Close the connection
    close(new_fd);
  }

  return 0;
}