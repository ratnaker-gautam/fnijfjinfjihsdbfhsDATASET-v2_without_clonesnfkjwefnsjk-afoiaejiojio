//GEMINI-pro DATASET v1.0 Category: Networking ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_LEN 1024

int main() {
  // Initialize the server socket
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Could not create server socket");
    exit(1);
  }

  // Set up server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Could not bind socket to address");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_socket, 5) < 0) {
    perror("Could not listen for incoming connections");
    exit(1);
  }

  printf("Server is listening on port %d\n", PORT);

  // Accept incoming connections
  int client_socket;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  while ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) >= 0) {
    printf("Accepted connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Receive data from the client
    char buffer[MAX_LEN];
    int recv_len = recv(client_socket, buffer, MAX_LEN, 0);
    if (recv_len < 0) {
      perror("Could not receive data from client");
      close(client_socket);
      continue;
    }

    // Process the received data
    printf("Received data: %s\n", buffer);
    strtok(buffer, "\n");

    // Send data back to the client
    char response[MAX_LEN];
    snprintf(response, MAX_LEN, "Hello %s! You sent: %s", buffer, buffer);
    int send_len = send(client_socket, response, strlen(response), 0);
    if (send_len < 0) {
      perror("Could not send data to client");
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