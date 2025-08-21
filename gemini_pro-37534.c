//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 5555

int main() {
  // Open the socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Bind the socket to the port
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(sock, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
    perror("bind");
    return 1;
  }

  // Listen for connections
  if (listen(sock, 5) < 0) {
    perror("listen");
    return 1;
  }

  // Accept a connection
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int client_sock = accept(sock, (struct sockaddr *) &client_addr, &client_addr_len);
  if (client_sock < 0) {
    perror("accept");
    return 1;
  }

  // Read data from the client
  char buffer[1024];
  int n = read(client_sock, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    return 1;
  }

  // Write data to the client
  n = write(client_sock, buffer, n);
  if (n < 0) {
    perror("write");
    return 1;
  }

  // Close the client socket
  close(client_sock);

  // Close the socket
  close(sock);

  return 0;
}