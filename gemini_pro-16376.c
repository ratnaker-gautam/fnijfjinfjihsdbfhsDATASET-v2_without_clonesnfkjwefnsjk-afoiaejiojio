//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9000
#define MAX_CONNECTIONS 5

int main() {
  int server_socket, client_socket, addr_len;
  struct sockaddr_in server_addr, client_addr;
  char buffer[256];

  // Create the server socket
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("socket");
    return 1;
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the server socket to the address
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    return 1;
  }

  // Listen for incoming connections
  if (listen(server_socket, MAX_CONNECTIONS) < 0) {
    perror("listen");
    return 1;
  }

  // Accept incoming connections
  while (1) {
    addr_len = sizeof(client_addr);
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
    if (client_socket < 0) {
      perror("accept");
      continue;
    }

    // Receive data from the client
    memset(buffer, 0, sizeof(buffer));
    if (recv(client_socket, buffer, sizeof(buffer), 0) < 0) {
      perror("recv");
      close(client_socket);
      continue;
    }

    // Print the data received from the client
    printf("Received: %s\n", buffer);

    // Send data to the client
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "Hello from the server!");
    if (send(client_socket, buffer, strlen(buffer), 0) < 0) {
      perror("send");
      close(client_socket);
      continue;
    }

    // Close the client socket
    close(client_socket);
  }

  // Close the server socket
  close(server_socket);

  return 0;
}