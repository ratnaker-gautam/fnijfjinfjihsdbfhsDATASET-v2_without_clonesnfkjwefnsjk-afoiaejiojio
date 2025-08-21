//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

int main() {
  int server_socket, client_socket;
  struct sockaddr_in server_address, client_address;
  int addr_len = sizeof(struct sockaddr_in);
  char buffer[BUFFER_SIZE];

  // Create server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set server address
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind server socket to address
  if (bind(server_socket, (struct sockaddr *)&server_address, addr_len) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for connections
  if (listen(server_socket, MAX_CONNECTIONS) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // Accept incoming connection
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addr_len);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Get client IP address
    char *client_ip = inet_ntoa(client_address.sin_addr);

    // Receive message from client
    int recv_len = recv(client_socket, buffer, BUFFER_SIZE, 0);
    if (recv_len == -1) {
      perror("recv");
      close(client_socket);
      continue;
    }

    // Print received message
    printf("Received message from %s: %s\n", client_ip, buffer);

    // Send response to client
    char *response = "Hello from server!";
    int send_len = send(client_socket, response, strlen(response), 0);
    if (send_len == -1) {
      perror("send");
      close(client_socket);
      continue;
    }

    // Close client socket
    close(client_socket);
  }

  // Close server socket
  close(server_socket);

  return 0;
}