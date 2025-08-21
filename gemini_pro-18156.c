//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum number of ports to scan
#define MAX_PORTS 100

// Define the port range to scan
#define START_PORT 1
#define END_PORT 65535

// Define the timeout value for the scan in seconds
#define TIMEOUT 1

// Create a socket for scanning
int create_socket() {
  int sockfd;

  // Create a new socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the socket timeout
  struct timeval tv;
  tv.tv_sec = TIMEOUT;
  tv.tv_usec = 0;
  if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) == -1) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  return sockfd;
}

// Scan a single port
int scan_port(int sockfd, struct sockaddr_in addr, int port) {
  // Set the port in the address structure
  addr.sin_port = htons(port);

  // Connect to the port
  if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == 0) {
    // The port is open
    return 1;
  } else {
    // The port is closed
    return 0;
  }
}

// Scan a range of ports
void scan_ports(int sockfd, struct sockaddr_in addr, int start_port, int end_port) {
  // Iterate over the ports in the range
  for (int port = start_port; port <= end_port; port++) {
    // Scan the port
    int is_open = scan_port(sockfd, addr, port);

    // Print the port number and whether it is open or closed
    if (is_open) {
      printf("Port %d is open\n", port);
    } else {
      printf("Port %d is closed\n", port);
    }
  }
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the user has provided the target IP address
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <target IP address>\n", argv[0]);
    exit(EXIT_FAILURE);
  }

  // Create a socket for scanning
  int sockfd = create_socket();

  // Create the address structure for the target IP address
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = inet_addr(argv[1]);

  // Scan the ports
  scan_ports(sockfd, addr, START_PORT, END_PORT);

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}