//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_RANGE 65535

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <IP address>\n", argv[0]);
    return EXIT_FAILURE;
  }

  // Get the IP address from the command line
  char *ip_address = argv[1];

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set up the sockaddr_in structure
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(0);  // Any port
  addr.sin_addr.s_addr = inet_addr(ip_address);

  // Bind the socket to the address
  if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Get the port number
  int port = ntohs(addr.sin_port);

  // Scan the ports
  for (int i = 0; i < PORT_RANGE; i++) {
    // Set up the destination address
    struct sockaddr_in dest_addr;
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(port + i);
    dest_addr.sin_addr.s_addr = inet_addr(ip_address);

    // Connect to the destination address
    if (connect(sock, (struct sockaddr *)&dest_addr, sizeof(dest_addr)) == 0) {
      printf("Port %d: open\n", port + i);
    }
  }

  // Close the socket
  close(sock);

  return EXIT_SUCCESS;
}