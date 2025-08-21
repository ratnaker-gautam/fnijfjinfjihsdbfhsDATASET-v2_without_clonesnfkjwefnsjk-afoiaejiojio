//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: distributed
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
  int sockfd;
  struct sockaddr_in servaddr, cliaddr;

  // Create a UDP socket
  if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Initialize the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = INADDR_ANY;

  // Bind the socket to the server address
  if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  int len, n;
  char buffer[1024];

  // Continuously receive packets from clients
  while (1) {
    len = sizeof(cliaddr);

    // Receive a packet from a client
    n = recvfrom(sockfd, (char *)buffer, sizeof(buffer), MSG_WAITALL, (struct sockaddr *)&cliaddr, &len);

    // Print the client's IP address and port
    printf("Packet received from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

    // Print the packet data
    printf("Packet data: %s\n", buffer);
  }

  // Close the socket
  close(sockfd);

  return 0;
}