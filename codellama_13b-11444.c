//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX_PORTS 1000

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <ip address>\n", argv[0]);
    return 1;
  }

  char *ip_addr = argv[1];

  // Convert IP address to binary form
  struct in_addr addr;
  inet_aton(ip_addr, &addr);

  // Create socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Set up socket options
  int opt = 1;
  setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  // Create port scanner
  int ports[MAX_PORTS];
  for (int i = 0; i < MAX_PORTS; i++) {
    ports[i] = i + 1;
  }

  // Scan ports
  int i = 0;
  while (i < MAX_PORTS) {
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(ports[i]);
    server.sin_addr = addr;

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
      printf("Port %d is open\n", ports[i]);
    }

    i++;
  }

  // Clean up
  close(sock);

  return 0;
}