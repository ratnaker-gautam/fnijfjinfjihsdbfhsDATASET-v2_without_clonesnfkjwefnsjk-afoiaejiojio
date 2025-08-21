//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_CONNECTIONS 10
#define MAX_BUFFER_SIZE 1024

int main() {
  // Create a socket
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);

  // Set up address structure
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = inet_addr("127.0.0.1");
  server_address.sin_port = htons(8080);

  // Bind socket to address
  bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address));

  // Listen for incoming connections
  listen(server_fd, MAX_CONNECTIONS);

  // Accept incoming connections
  int client_fd = accept(server_fd, NULL, NULL);

  // Set up buffer for receiving data
  char buffer[MAX_BUFFER_SIZE];

  // Receive data from client
  recv(client_fd, buffer, MAX_BUFFER_SIZE, 0);

  // Print received data
  printf("Received data: %s\n", buffer);

  // Send data to client
  send(client_fd, "Hello from server!", strlen("Hello from server!"), 0);

  // Close client connection
  close(client_fd);

  // Close server connection
  close(server_fd);

  return 0;
}