//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: protected
// Simple Web Server

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  int sockfd, new_fd;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t cli_len;
  char buffer[256];
  char response[256];

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Socket creation error");
    exit(1);
  }

  // Initialize server address
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(8080);

  // Bind socket to address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Bind error");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sockfd, 3) < 0) {
    perror("Listen error");
    exit(1);
  }

  printf("Server listening on port 8080...\n");

  // Accept incoming connections
  while (1) {
    cli_len = sizeof(cli_addr);
    new_fd = accept(sockfd, (struct sockaddr *)&cli_addr, &cli_len);
    if (new_fd < 0) {
      perror("Accept error");
      exit(1);
    }

    // Read from socket
    int bytes_read = read(new_fd, buffer, 256);
    if (bytes_read < 0) {
      perror("Read error");
      exit(1);
    }

    // Print received message
    printf("Received message: %s\n", buffer);

    // Send response
    sprintf(response, "Hello, client! You said: %s", buffer);
    if (write(new_fd, response, strlen(response)) < 0) {
      perror("Write error");
      exit(1);
    }

    // Close connection
    close(new_fd);
  }

  return 0;
}