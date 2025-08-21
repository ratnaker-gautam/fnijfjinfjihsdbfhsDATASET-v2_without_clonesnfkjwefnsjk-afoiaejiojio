//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void scanPorts(int startPort, int endPort) {
  int sock, port;
  struct sockaddr_in server;
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set the address and port of the server
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(0);

  // Bind the socket to any address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Set the port range to scan
  startPort = htons(startPort);
  endPort = htons(endPort);

  // Scan the port range
  for (port = startPort; port <= endPort; port++) {
    // Create a socket option to use the port as the source port
    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Connect to the port
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
      perror("Connection failed");
      continue;
    }

    // Send a SYN packet to the port
    send(sock, "SYN", 3, 0);

    // Wait for a response
    recv(sock, buffer, 256, 0);

    // Print the port and the response
    printf("%d %s\n", port, buffer);

    // Close the socket
    close(sock);
  }

  // Close the socket
  close(sock);
}

int main() {
  // Set the start and end ports
  int startPort = 1024;
  int endPort = 65535;

  // Scan the port range
  scanPorts(startPort, endPort);

  return 0;
}