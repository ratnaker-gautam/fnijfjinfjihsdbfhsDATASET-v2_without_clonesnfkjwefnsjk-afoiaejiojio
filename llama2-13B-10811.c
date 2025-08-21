//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: happy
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
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Connection failed");
    exit(1);
  }

  // Print a happy message
  printf("Hey there, happy scanning! 😊\n");

  // Scan for open ports
  for (port = 1; port <= PORT_RANGE; port++) {
    // Build the socket address
    server_addr.sin_port = htons(port);

    // Send a request to the server
    send(sock, "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n", 256, 0);

    // Receive the response
    recv(sock, buffer, 256, 0);

    // Check if the port is open
    if (strstr(buffer, "HTTP/1.1 200 OK") != NULL) {
      printf("Port %d is open! 😄\n", ntohs(server_addr.sin_port));
    }
  }

  // Close the socket
  close(sock);

  return 0;
}