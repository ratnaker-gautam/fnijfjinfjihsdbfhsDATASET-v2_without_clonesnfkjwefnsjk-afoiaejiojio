//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int server_fd, client_fd;
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in client_addr, server_addr;
  char buffer[256];

  // Create a listening socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
      perror("accept failed");
      continue;
    }

    // Read data from the client
    read(client_fd, buffer, 256);

    // Check if the client is the loopback address
    if (inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr) <= 0) {
      printf("Blocking incoming connection from %s\n", inet_ntoa(client_addr.sin_addr));
      close(client_fd);
      continue;
    }

    // Allow the connection and print a message
    printf("Allowing connection from %s\n", inet_ntoa(client_addr.sin_addr));
    send(client_fd, "Hello, client!", 13, 0);

    // Close the client socket
    close(client_fd);
  }

  return 0;
}