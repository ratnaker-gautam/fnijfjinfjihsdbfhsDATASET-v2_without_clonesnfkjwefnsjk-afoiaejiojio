//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void scan_ports(int sock, char *host) {
  struct sockaddr_in server_addr;
  socklen_t server_len = sizeof(server_addr);
  char buffer[256];

  // Set up the socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80); // default port for HTTP
  inet_pton(AF_INET, host, &server_addr.sin_addr);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, server_len) < 0) {
    perror("connect() failed");
    exit(EXIT_FAILURE);
  }

  // Send a SYN packet to the server to initiate the scan
  send(sock, "SYN", 3, 0);

  // Receive the response from the server
  recv(sock, buffer, 256, 0);

  // Parse the response and print the open ports
  char *ptr = strtok(buffer, " ");
  while (ptr != NULL) {
    int port = atoi(ptr);
    if (port > 0 && port < PORT_RANGE) {
      printf("Port %d is open on %s\n", port, host);
    }
    ptr = strtok(NULL, " ");
  }

  // Close the socket
  close(sock);
}

int main() {
  char *hosts[] = {"google.com", "amazon.com", "facebook.com"};
  int i;

  for (i = 0; i < sizeof(hosts) / sizeof(hosts[0]); i++) {
    scan_ports(0, hosts[i]);
  }

  return 0;
}