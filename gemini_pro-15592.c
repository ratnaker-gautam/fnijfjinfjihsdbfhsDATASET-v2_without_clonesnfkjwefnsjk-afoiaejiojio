//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORTS 1000

int main(int argc, char *argv[]) {
  // Check if the user has provided an IP address
  if (argc < 2) {
    printf("Usage: %s <IP address>\n", argv[0]);
    return 1;
  }

  // Get the IP address from the command line
  char *ip_address = argv[1];

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return 1;
  }

  // Set the socket options
  int optval = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
    perror("setsockopt");
    return 1;
  }

  // Set the target IP address and port
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = inet_addr(ip_address);
  addr.sin_port = htons(0);

  // Bind the socket to the target IP address and port
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    return 1;
  }

  // Get the port number that the socket was bound to
  socklen_t addr_len = sizeof(addr);
  if (getsockname(sockfd, (struct sockaddr *)&addr, &addr_len) == -1) {
    perror("getsockname");
    return 1;
  }

  // Print the port number that the socket was bound to
  printf("Socket bound to port: %d\n", ntohs(addr.sin_port));

  // Scan the ports
  for (int port = 1; port <= MAX_PORTS; port++) {
    // Set the target port
    addr.sin_port = htons(port);

    // Connect to the target port
    int connfd = connect(sockfd, (struct sockaddr *)&addr, sizeof(addr));

    // Check if the connection was successful
    if (connfd != -1) {
      // Print the port number that was open
      printf("Port %d is open\n", port);

      // Close the connection
      close(connfd);
    }
  }

  // Close the socket
  close(sockfd);

  return 0;
}