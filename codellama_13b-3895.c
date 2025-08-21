//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: curious
/*
 * A curious C client-server application example program
 *
 * Author: [Your Name]
 * Date: [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
  int sock, client_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUF_SIZE];

  // Create socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(1);
  }

  // Setup server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen() failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept incoming connections
  client_sock = accept(sock, (struct sockaddr *) &client_addr, &client_len);
  if (client_sock < 0) {
    perror("accept() failed");
    exit(1);
  }

  // Read data from client
  int bytes_read = read(client_sock, buffer, BUF_SIZE);
  if (bytes_read < 0) {
    perror("read() failed");
    exit(1);
  }

  // Print received data
  printf("Received %d bytes from client\n", bytes_read);
  printf("Data: %s\n", buffer);

  // Close socket
  close(sock);

  return 0;
}