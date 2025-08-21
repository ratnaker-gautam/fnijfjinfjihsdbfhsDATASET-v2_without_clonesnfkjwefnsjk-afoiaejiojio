//GEMINI-pro DATASET v1.0 Category: Networking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/in.h>

#define PORT 5000
#define BUFFER_SIZE 1024

int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Create a server address
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the server address
  if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 5) < 0) {
    perror("Error listening for connections");
    exit(1);
  }

  // Accept an incoming connection
  int client_sock;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  client_sock = accept(sock, (struct sockaddr*)&client_addr, &client_addr_len);
  if (client_sock < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Read data from the client
  char buffer[BUFFER_SIZE];
  while (1) {
    memset(buffer, 0, BUFFER_SIZE);
    int n = read(client_sock, buffer, BUFFER_SIZE);
    if (n < 0) {
      perror("Error reading from client");
      exit(1);
    } else if (n == 0) {
      printf("Client closed connection\n");
      break;
    } else {
      printf("Received message from client: %s\n", buffer);
    }

    // Write data to the client
    memset(buffer, 0, BUFFER_SIZE);
    printf("Enter message to send to client: ");
    fgets(buffer, BUFFER_SIZE, stdin);
    n = write(client_sock, buffer, strlen(buffer));
    if (n < 0) {
      perror("Error writing to client");
      exit(1);
    }
  }

  // Close the client socket
  close(client_sock);

  // Close the server socket
  close(sock);

  return 0;
}