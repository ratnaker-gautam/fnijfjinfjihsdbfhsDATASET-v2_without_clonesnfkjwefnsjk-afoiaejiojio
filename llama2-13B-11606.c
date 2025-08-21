//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_HOST_LENGTH 1024
#define MAX_PORT_RANGE 65535

// Function to scan for open ports on a given host and port range
void scan_ports(const char *host, uint16_t start_port, uint16_t end_port) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(start_port);
  inet_pton(AF_INET, host, &server_addr.sin_addr);

  // Create a list of sockets to store the scan results
  struct sockaddr_in *sock_addr_list = (struct sockaddr_in *)calloc(MAX_PORT_RANGE - start_port + 1, sizeof(struct sockaddr_in));
  if (sock_addr_list == NULL) {
    perror("memory allocation failed");
    exit(EXIT_FAILURE);
  }

  // Scan for open ports
  for (uint16_t i = start_port; i <= end_port; i++) {
    sock_addr_list[i - start_port].sin_port = htons(i);
    sock_addr_list[i - start_port].sin_addr = server_addr.sin_addr;

    // Connect to the port and check if it's open
    if (connect(sock, (struct sockaddr *)&sock_addr_list[i - start_port], sizeof(struct sockaddr_in)) == 0) {
      // Port is open, print the result
      printf("Port %d is open on %s\n", i, host);
    }
  }

  // Clean up
  close(sock);
  free(sock_addr_list);
}

int main() {
  // Scan for open ports on example.com, starting from port 22 and going up to 80
  scan_ports("example.com", 22, 80);

  return 0;
}