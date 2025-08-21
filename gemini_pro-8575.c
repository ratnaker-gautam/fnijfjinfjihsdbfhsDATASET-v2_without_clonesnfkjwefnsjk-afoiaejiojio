//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the maximum number of ports to scan
#define MAX_PORTS 1024

// Define the port numbers to scan
int ports[] = {
  21, 22, 23, 25, 53, 80, 110, 135, 139, 143,
  443, 445, 513, 514, 515, 873, 993, 995, 1024
};

// Define the number of ports to scan
int num_ports = sizeof(ports) / sizeof(int);

// Function to scan a port
int scan_port(char *ip, int port) {
  int sockfd;
  struct sockaddr_in serv_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return -1;
  }

  // Set the server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr(ip);
  serv_addr.sin_port = htons(port);

  // Attempt to connect to the port
  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    return 0;
  }

  // Close the socket
  close(sockfd);

  // Return 1 if the port is open
  return 1;
}

// Function to print the results of the scan
void print_results(char *ip, int *ports, int num_ports) {
  int i;

  printf("Scanning %s for open ports...\n", ip);

  for (i = 0; i < num_ports; i++) {
    if (scan_port(ip, ports[i])) {
      printf("Port %d is open\n", ports[i]);
    }
  }
}

// Main function
int main(int argc, char *argv[]) {
  char *ip;
  int i;

  // Check if the user has provided an IP address
  if (argc < 2) {
    fprintf(stderr, "Usage: %s <ip address>\n", argv[0]);
    return 1;
  }

  // Get the IP address
  ip = argv[1];

  // Print the results of the scan
  print_results(ip, ports, num_ports);

  return 0;
}