//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[1024];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(1);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(0);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, PORT_RANGE) < 0) {
    perror("listen() failed");
    exit(1);
  }

  printf("Port scanner started on port %d...\n", sock);

  // Loop through the port range and perform the scan
  for (port = 1; port <= PORT_RANGE; port++) {
    // Connect to the server on the current port
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
      perror("connect() failed");
      continue;
    }

    // Send a request to the server and receive the response
    send(sock, "GET / HTTP/1.1\r\nHost: unknown\r\n\r\n", 1024, 0);
    recv(sock, buffer, 1024, 0);

    // Print the response from the server
    printf("Server response on port %d: %s\n", port, buffer);

    // Close the connection
    close(sock);
  }

  return 0;
}