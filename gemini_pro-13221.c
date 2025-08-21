//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
  // I am grateful for the opportunity to write this port scanner.
  // It is a simple program, but it can be very useful for finding open ports on a remote host.
  // I hope that you find it helpful.

  // First, we need to create a socket.
  // We will use the TCP protocol, which is the most common protocol for port scanning.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Now, we need to set up the socket address structure.
  // This structure tells the socket which host and port to connect to.
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  addr.sin_port = htons(8080);

  // Next, we need to connect the socket to the remote host.
  if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Now that we are connected to the remote host, we can start scanning for open ports.
  // We will do this by sending a series of packets to the remote host, each packet with a different destination port.
  // If a packet is received by the remote host, then the port is open.
  for (int port = 1; port <= 65535; port++) {
    // Set the destination port for the packet.
    addr.sin_port = htons(port);

    // Send the packet to the remote host.
    if (sendto(sockfd, "", 0, 0, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
      perror("sendto");
      exit(EXIT_FAILURE);
    }

    // Receive the packet from the remote host.
    char buf[1024];
    int n = recvfrom(sockfd, buf, sizeof(buf), 0, NULL, NULL);

    // If the packet was received, then the port is open.
    if (n > 0) {
      printf("Port %d is open.\n", port);
    }
  }

  // Close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}