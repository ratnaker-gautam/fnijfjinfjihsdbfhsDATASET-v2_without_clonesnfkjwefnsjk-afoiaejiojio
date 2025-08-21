//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: automated
// A unique TCP/IP Programming example program in an automated style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(void) {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUFFER_SIZE];

  // Create socket
  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind server address to socket
  if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("Bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections
  client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
  if (client_fd < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  // Send message to client
  snprintf(buffer, BUFFER_SIZE, "Hello, client %s\n", inet_ntoa(client_addr.sin_addr));
  if (send(client_fd, buffer, strlen(buffer), 0) < 0) {
    perror("Send failed");
    exit(EXIT_FAILURE);
  }

  // Receive message from client
  if (recv(client_fd, buffer, BUFFER_SIZE, 0) < 0) {
    perror("Recv failed");
    exit(EXIT_FAILURE);
  }

  // Print received message
  printf("Received message: %s\n", buffer);

  // Close socket
  close(client_fd);
  close(server_fd);

  return 0;
}