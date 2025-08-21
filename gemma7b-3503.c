//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define MAX_PACKET_SIZE 1024

typedef struct Packet {
  char data[MAX_PACKET_SIZE];
  int length;
  time_t timestamp;
} Packet;

int main() {
  // Create a UDP socket
  int sockfd = socket(AF_INET, SOCK_DGRAM, htons(5000));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  struct sockaddr_in sock_addr;
  sock_addr.sin_family = AF_INET;
  sock_addr.sin_port = htons(5000);
  if (bind(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr)) < 0) {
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

    // Update the packet information
    packet.length = recv_len;
    packet.timestamp = time(NULL);

    // Print the packet information
    printf("Received packet from %s:%d, length %d, timestamp %ld\n", inet_ntoa((struct in_addr *)&packet.data), htons(sock_addr.sin_port), packet.length, packet.timestamp);
  }

  return 0;
}