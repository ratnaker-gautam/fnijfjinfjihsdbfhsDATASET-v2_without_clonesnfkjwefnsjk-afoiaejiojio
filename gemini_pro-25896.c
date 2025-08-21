//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: ephemeral
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT_START 1
#define PORT_END 65535
#define BUFF_SIZE 4096

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <ip address>\n", argv[0]);
    return 1;
  }

  // Create a socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return 1;
  }

  // Set the socket options.
  int optval = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
    perror("setsockopt");
    return 1;
  }

  // Set the socket timeout.
  struct timeval timeout;
  timeout.tv_sec = 1;
  timeout.tv_usec = 0;
  if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) {
    perror("setsockopt");
    return 1;
  }

  // Set the server address.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT_START);
  if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) != 1) {
    perror("inet_pton");
    return 1;
  }

  // Loop through all the ports.
  int port;
  for (port = PORT_START; port <= PORT_END; port++) {
    server_addr.sin_port = htons(port);

    // Connect to the server.
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0) {
      printf("Port %d is open.\n", port);
    } else {
      printf("Port %d is closed.\n", port);
    }
  }

  // Close the socket.
  close(sockfd);

  return 0;
}