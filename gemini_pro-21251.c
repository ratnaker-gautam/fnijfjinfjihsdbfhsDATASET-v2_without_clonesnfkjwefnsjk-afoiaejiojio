//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Define the maximum number of ports to scan
#define MAX_PORTS 100

// Define the port range to scan
#define START_PORT 1
#define END_PORT 65535

// Function to scan a single port
int scan_port(char *ip, int port) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return -1;
  }

  // Set the socket timeout
  struct timeval tv;
  tv.tv_sec = 1;
  tv.tv_usec = 0;
  if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
    perror("setsockopt");
    return -1;
  }

  // Connect to the port
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = inet_addr(ip);
  if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    return -1;
  }

  // Close the socket
  close(sock);

  // Return 0 if the port is open, -1 otherwise
  return 0;
}

// Function to scan a range of ports
int scan_ports(char *ip, int start_port, int end_port) {
  // Check if the start port is valid
  if (start_port < START_PORT || start_port > END_PORT) {
    fprintf(stderr, "Invalid start port: %d\n", start_port);
    return -1;
  }

  // Check if the end port is valid
  if (end_port < START_PORT || end_port > END_PORT || end_port < start_port) {
    fprintf(stderr, "Invalid end port: %d\n", end_port);
    return -1;
  }

  // Scan the ports
  int open_ports = 0;
  for (int port = start_port; port <= end_port; port++) {
    if (scan_port(ip, port) == 0) {
      printf("Port %d is open\n", port);
      open_ports++;
    }
  }

  // Return the number of open ports
  return open_ports;
}

// Main function
int main(int argc, char *argv[]) {
  // Check if the correct number of arguments are provided
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <ip address>\n", argv[0]);
    return -1;
  }

  // Get the IP address from the command line
  char *ip = argv[1];

  // Scan the ports
  int open_ports = scan_ports(ip, START_PORT, END_PORT);
  if (open_ports == -1) {
    return -1;
  }

  // Print the number of open ports
  printf("Found %d open ports\n", open_ports);

  return 0;
}