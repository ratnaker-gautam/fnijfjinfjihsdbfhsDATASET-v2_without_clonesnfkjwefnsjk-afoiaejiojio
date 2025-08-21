//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 4567

int main() {
  int sock1, sock2;
  struct sockaddr_in server, client;
  char buffer[256];

  // Create socket 1 (server)
  sock1 = socket(AF_INET, SOCK_STREAM, 0);
  if (sock1 < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number for server
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr("127.0.0.1");
  server.sin_port = htons(PORT);

  // Bind socket 1 to address and port
  if (bind(sock1, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock1, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  // Create socket 2 (client)
  sock2 = socket(AF_INET, SOCK_STREAM, 0);
  if (sock2 < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number for client
  client.sin_family = AF_INET;
  client.sin_addr.s_addr = inet_addr("127.0.0.2");
  client.sin_port = htons(PORT);

  // Connect socket 2 to server
  if (connect(sock2, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Connecting failed");
    exit(EXIT_FAILURE);
  }

  printf("Client connected to server...\n");

  // Send data from client to server
  strcpy(buffer, "Hello, Server!");
  send(sock2, buffer, strlen(buffer), 0);

  // Receive data from server to client
  recv(sock1, buffer, 256, 0);
  printf("Received message from server: %s\n", buffer);

  // Close sockets
  close(sock1);
  close(sock2);

  return 0;
}