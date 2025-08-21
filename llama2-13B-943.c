//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
  int sock, port;
  struct sockaddr_in server;
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_port = htons(1234);
  server.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Error listening for incoming connections");
    exit(1);
  }

  // Accept an incoming connection
  sock = accept(sock, NULL, NULL);
  if (sock < 0) {
    perror("Error accepting incoming connection");
    exit(1);
  }

  // Send a greeting message
  send(sock, "Hello, this is a port scanner! 😈\n", 256, 0);

  // Loop through the port range and print the open ports
  for (port = 1; port <= PORT_RANGE; port++) {
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
      printf("Port %d is open! 😱\n", port);
    }
  }

  // Close the socket
  close(sock);

  return 0;
}