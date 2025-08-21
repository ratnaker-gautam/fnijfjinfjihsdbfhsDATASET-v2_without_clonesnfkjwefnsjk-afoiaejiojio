//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
  printf("👋 Hey there, fellow hacker! Let's go on an adventure and explore some ports! 🚀\n");

  int sock, port;
  struct sockaddr_in server;
  socklen_t slen = sizeof(server);
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Error creating socket: ");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server, slen) < 0) {
    perror("Error connecting to server: ");
    exit(EXIT_FAILURE);
  }

  // Print the server's banner
  printf("Connected to %s\n", inet_ntoa(server.sin_addr));

  // Scan for open ports
  for (port = 1; port < PORT_RANGE; port++) {
    printf("🔍 Scanning port %d...\n", port);

    // Send a SYN packet to the port
    if (send(sock, "SYN", 3, 0) < 0) {
      perror("Error sending SYN packet: ");
      continue;
    }

    // Wait for a response
    if (recv(sock, buffer, 256, 0) < 0) {
      perror("Error receiving response: ");
      continue;
    }

    // Print the response
    printf("Received response: %s\n", buffer);

    // Close the connection
    if (close(sock) < 0) {
      perror("Error closing connection: ");
    }
  }

  // Close the socket
  if (close(sock) < 0) {
    perror("Error closing socket: ");
  }

  printf("👍 Done scanning ports! 😊\n");
  return 0;
}