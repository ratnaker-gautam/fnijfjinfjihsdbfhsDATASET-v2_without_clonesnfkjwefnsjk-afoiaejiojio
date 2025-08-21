//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: detailed
// C Port Scanner Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUFFER 1024
#define MAX_PORTS 100

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <ip_address>\n", argv[0]);
    return 1;
  }

  // Get the IP address from the command line
  char *ip_address = argv[1];

  // Create a socket for connecting to the remote host
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("socket");
    return 1;
  }

  // Set up the address structure for connecting to the remote host
  struct sockaddr_in address;
  address.sin_family = AF_INET;
  address.sin_port = htons(0);
  if (inet_pton(AF_INET, ip_address, &address.sin_addr) != 1) {
    fprintf(stderr, "Invalid IP address: %s\n", ip_address);
    return 1;
  }

  // Scan ports 1 to 100
  for (int port = 1; port <= MAX_PORTS; port++) {
    // Set the port number in the address structure
    address.sin_port = htons(port);

    // Connect to the remote host on the specified port
    if (connect(sock, (struct sockaddr *)&address, sizeof(address)) == -1) {
      // Failed to connect, try the next port
      continue;
    }

    // Print the open port number and description
    printf("Port %d is open\n", port);

    // Close the socket
    close(sock);

    // Exit the loop
    break;
  }

  // Clean up
  close(sock);

  return 0;
}