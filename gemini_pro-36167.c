//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

// Ephemeral style
#define PORT 8080
#define SIZE 1024

int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Bind the socket to an address
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    return 1;
  }

  // Listen for connections
  if (listen(sock, 5) < 0) {
    perror("listen");
    return 1;
  }

  // Accept a connection
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept");
    return 1;
  }

  // Receive data from the client
  char buffer[SIZE];
  int len;
  while ((len = recv(client_sock, buffer, SIZE, 0)) > 0) {
    // Send the data back to the client
    send(client_sock, buffer, len, 0);
  }

  // Close the sockets
  close(client_sock);
  close(sock);

  return 0;
}