//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT 8080

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr;
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[1024];

  // Initialize server socket
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept client connection
  client_len = sizeof(client_addr);
  if (accept(sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Client connected from %s...\n", inet_ntoa(client_addr.sin_addr));

  // Read data from client
  read(sock, buffer, 1024);
  printf("Received message from client: %s\n", buffer);

  // Send data to client
  char *message = "Hello, client!";
  send(sock, message, strlen(message), 0);

  // Close client socket
  close(sock);

  return 0;
}