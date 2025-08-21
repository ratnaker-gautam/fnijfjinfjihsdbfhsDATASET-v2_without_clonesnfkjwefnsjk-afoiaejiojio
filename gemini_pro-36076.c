//GEMINI-pro DATASET v1.0 Category: Networking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>

// A simple echo server
int main(int argc, char** argv) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to an address
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(12345);
  if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for connections
  if (listen(sock, 5) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept a connection
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int client_sock = accept(sock, (struct sockaddr*)&client_addr, &client_addr_len);
  if (client_sock == -1) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  // Read data from the client
  char buf[256];
  int bytes_read;
  while ((bytes_read = read(client_sock, buf, sizeof(buf))) > 0) {
    // Echo the data back to the client
    if (write(client_sock, buf, bytes_read) == -1) {
      perror("write");
      exit(EXIT_FAILURE);
    }
  }

  // Close the client socket
  close(client_sock);

  // Close the server socket
  close(sock);

  return 0;
}