//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the maximum number of ports to scan
#define MAX_PORTS 100

// Define the port range to scan
#define START_PORT 1
#define END_PORT 65535

// Define the timeout value for the scan in seconds
#define TIMEOUT 1

// Function to scan a single port
int scan_port(char *ip, int port) {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return -1;
  }

  // Set the socket timeout
  struct timeval timeout;
  timeout.tv_sec = TIMEOUT;
  timeout.tv_usec = 0;
  if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) {
    perror("setsockopt");
    return -1;
  }

  // Connect to the port
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = inet_addr(ip);
  if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    return 0;
  }

  // Close the socket
  close(sockfd);

  // Return 1 if the port is open
  return 1;
}

// Function to scan a range of ports
int scan_ports(char *ip, int start_port, int end_port) {
  int open_ports = 0;

  // Iterate over the range of ports
  for (int port = start_port; port <= end_port; port++) {
    // Scan the port
    if (scan_port(ip, port)) {
      printf("Port %d is open\n", port);
      open_ports++;
    }
  }

  // Return the number of open ports
  return open_ports;
}

// Main function
int main(int argc, char *argv[]) {
  // Check the arguments
  if (argc != 2) {
    printf("Usage: %s <ip>\n", argv[0]);
    return -1;
  }

  // Scan the ports
  int open_ports = scan_ports(argv[1], START_PORT, END_PORT);

  // Print the results
  printf("Found %d open ports\n", open_ports);

  return 0;
}