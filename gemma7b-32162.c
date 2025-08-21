//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 1024

typedef struct Packet {
  char data[MAX_PACKET_SIZE];
  int sequence_number;
  int priority;
} Packet;

int main() {
  // Create a UDP socket
  int sockfd = socket(AF_INET, SOCK_DGRAM, htons(5000));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(5000);
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for packets
  Packet packet;
  while (1) {
    // Receive a packet
    int recv_len = recvfrom(sockfd, packet.data, MAX_PACKET_SIZE, 0, NULL, NULL);
    if (recv_len < 0) {
      perror("Error receiving packet");
      exit(1);
    }

    // Print the packet information
    printf("Received packet with sequence number %d, priority %d, and data:\n", packet.sequence_number, packet.priority);
    for (int i = 0; i < recv_len; i++) {
      printf("%c ", packet.data[i]);
    }
    printf("\n");
  }

  // Close the socket
  close(sockfd);

  return 0;
}