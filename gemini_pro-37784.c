//GEMINI-pro DATASET v1.0 Category: Networking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to an address
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(12345);
  if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for connections
  if (listen(sock, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept a connection
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock == -1) {
    perror("accept");
    return EXIT_FAILURE;
  }

  // Send a message to the client
  const char *msg = "Hello, world!\n";
  if (send(client_sock, msg, strlen(msg), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Close the client socket
  close(client_sock);

  // Close the socket
  close(sock);

  return EXIT_SUCCESS;
}