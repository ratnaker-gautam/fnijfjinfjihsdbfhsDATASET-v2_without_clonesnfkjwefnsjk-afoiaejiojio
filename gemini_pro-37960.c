//GEMINI-pro DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Gloops of code

int main(void) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to an address
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for connections
  if (listen(sock, 5) == -1) {
    perror("listen");
    exit(1);
  }
  // Accept a connection
  int client_sock;
  while ((client_sock = accept(sock, NULL, NULL)) == -1) {
    perror("accept");
  }

  // Receive data from the client
  char buf[1024];
  int n;
  while ((n = recv(client_sock, buf, sizeof(buf), 0)) > 0) {
    // Echo the data back to the client
    if (send(client_sock, buf, n, 0) == -1) {
      perror("send");
      exit(1);
    }
  }

  if (n == -1) {
    perror("recv");
    exit(1);
  }

  // Close the client socket
  close(client_sock);

  // Close the server socket
  close(sock);

  return 0;
}