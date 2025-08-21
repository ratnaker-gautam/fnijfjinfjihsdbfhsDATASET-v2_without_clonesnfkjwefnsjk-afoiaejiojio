//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
// A unique C port scanner program in a mathematical style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>

#define PORT_RANGE_START 1024
#define PORT_RANGE_END 65535
#define MAX_PORTS (PORT_RANGE_END - PORT_RANGE_START + 1)

// Function to scan a port and return its status
int scan_port(const char* hostname, int port) {
  int sock;
  struct sockaddr_in server;
  socklen_t server_len = sizeof(server);

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    return -1;
  }

  // Set up the server address
  server.sin_family = AF_INET;
  server.sin_port = htons(port);
  server.sin_addr.s_addr = inet_addr(hostname);

  // Connect to the server
  if (connect(sock, (struct sockaddr*)&server, server_len) < 0) {
    close(sock);
    return -1;
  }

  // If the connection is successful, the port is open
  close(sock);
  return 1;
}

// Function to scan a range of ports and print the open ones
void scan_range(const char* hostname, int port_start, int port_end) {
  int i;
  for (i = port_start; i <= port_end; i++) {
    if (scan_port(hostname, i) == 1) {
      printf("%d\n", i);
    }
  }
}

// Main function
int main(int argc, char* argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s hostname\n", argv[0]);
    return 1;
  }

  // Scan the range of ports
  scan_range(argv[1], PORT_RANGE_START, PORT_RANGE_END);

  return 0;
}