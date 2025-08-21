//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: all-encompassing
// This is a simple TCP/IP server program in C. It listens on a specified port for incoming connections and echoes back any data it receives.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket.
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to a port.
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections.
  if (listen(sock, 5) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept an incoming connection.
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_sock < 0) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  // Echo back any data received from the client.
  char buffer[1024];
  while (1) {
    ssize_t n = recv(client_sock, buffer, sizeof(buffer), 0);
    if (n < 0) {
      perror("recv");
      exit(EXIT_FAILURE);
    } else if (n == 0) {
      break;
    }
    if (send(client_sock, buffer, n, 0) < 0) {
      perror("send");
      exit(EXIT_FAILURE);
    }
  }

  // Close the client socket.
  close(client_sock);

  // Close the server socket.
  close(sock);

  return 0;
}