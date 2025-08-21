//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_PACKET_SIZE 1024

typedef struct QoS_Packet {
  int seq_num;
  char data[MAX_PACKET_SIZE];
  struct timeval timestamp;
} QoS_Packet;

int main() {
  // Create a UDP socket
  int sockfd = socket(AF_INET, SOCK_DGRAM, htons(5000));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  struct sockaddr_in serv_addr;
  serv_addr.sin_port = htons(5000);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for QoS packets
  while (1) {
    // Receive a packet
    QoS_Packet packet;
    int recv_len = recvfrom(sockfd, &packet, sizeof(packet), 0, NULL, NULL);

    // Check if the packet is valid
    if (recv_len < sizeof(packet) || packet.seq_num < 0) {
      continue;
    }

    // Print the packet information
    printf("Received packet with sequence number %d\n", packet.seq_num);
    printf("Packet data: %s\n", packet.data);
    printf("Packet timestamp: %ld.%ld seconds\n", packet.timestamp.tv_sec, packet.timestamp.tv_usec);
  }

  close(sockfd);
  return 0;
}