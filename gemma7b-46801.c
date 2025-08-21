//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_PACKET_SIZE 1024

int main() {
  int sockfd, connfd;
  struct sockaddr_in srv_addr, cli_addr;
  char packet[MAX_PACKET_SIZE];
  int packet_size, received_bytes, total_received_bytes = 0;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  srv_addr.sin_family = AF_INET;
  srv_addr.sin_port = htons(8080);
  if (bind(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for connections
  connfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
  if (connfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Receive packets
  while (received_bytes = recv(connfd, packet, MAX_PACKET_SIZE, 0) > 0) {
    total_received_bytes += received_bytes;
    packet_size = received_bytes;

    // Print the packet size
    printf("Received packet of size: %d bytes\n", packet_size);

    // Check if the packet size is greater than the maximum packet size
    if (packet_size > MAX_PACKET_SIZE) {
      printf("Error: packet size is greater than maximum packet size\n");
    }

    // Send a confirmation message
    send(connfd, "Packet received", 16, 0);
  }

  // Close the connection
  close(connfd);

  // Print the total number of received bytes
  printf("Total number of received bytes: %d\n", total_received_bytes);

  return 0;
}