//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main(int argc, char *argv[]) {
  // Create a TCP/IP socket
  int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd == -1) {
    perror("Failed to create socket");
    return 1;
  }

  // Set up the socket's address structure
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(12345);

  // Bind the socket to a port
  if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Failed to bind socket");
    return 1;
  }

  // Listen for incoming connections
  int backlog = 5;
  if (listen(socket_fd, backlog) == -1) {
    perror("Failed to listen on socket");
    return 1;
  }

  printf("Waiting for incoming connection...\n");

  // Accept incoming connections
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int client_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_fd == -1) {
    perror("Failed to accept connection");
    return 1;
  }

  // Handle the client's data
  char buffer[1024];
  int bytes_read = recv(client_fd, buffer, sizeof(buffer), 0);
  if (bytes_read <= 0) {
    printf("Client disconnected\n");
    close(client_fd);
    return 0;
  }

  printf("Received %d bytes from client: %s\n", bytes_read, buffer);

  // Send data back to the client
  char response[1024];
  sprintf(response, "Hello, client!\n");
  if (send(client_fd, response, sizeof(response), 0) == -1) {
    perror("Failed to send response");
    return 1;
  }

  // Close the socket
  close(client_fd);
  return 0;
}