//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  int addrlen = sizeof(client_addr);

  // Create a TCP socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) {
    perror("socket");
    exit(1);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_fd, 5) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept an incoming connection
  client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
  if (client_fd == -1) {
    perror("accept");
    exit(1);
  }

  // Read the message from the client
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  if (read(client_fd, buffer, sizeof(buffer)) == -1) {
    perror("read");
    exit(1);
  }

  // Process the message and send a response
  char response[1024];
  memset(response, 0, sizeof(response));
  sprintf(response, "Elementary, my dear Watson.\n");
  if (write(client_fd, response, sizeof(response)) == -1) {
    perror("write");
    exit(1);
  }

  // Close the client socket
  close(client_fd);

  // Close the server socket
  close(server_fd);

  return 0;
}