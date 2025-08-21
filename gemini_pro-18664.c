//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>


int main() {
  // Create a socket.
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to an address.
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(3000);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(sock, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for connections.
  if (listen(sock, 5) == -1) {
    perror("listen");
    exit(1);
  }

  // Accept a connection.
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock == -1) {
    perror("accept");
    exit(1);
  }

  // Read data from the client.
  char buffer[1024];
  int n = read(client_sock, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    exit(1);
  }

  // Write data to the client.
  n = write(client_sock, buffer, n);
  if (n == -1) {
    perror("write");
    exit(1);
  }

  // Close the client socket.
  close(client_sock);

  // Close the socket.
  close(sock);

  return 0;
}