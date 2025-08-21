//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PINGS 5
#define BUFFER_SIZE 128

int main() {
  int i, sockfd, ping_count = 0, send_bytes, recv_bytes;
  struct sockaddr_in servaddr;
  char buffer[BUFFER_SIZE];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_DGRAM, htons(8));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(65432);
  servaddr.sin_addr.s_addr = inet_addr("192.168.1.1");

  // Send and receive pings
  for (i = 0; i < MAX_PINGS; i++) {
    // Send a ping message
    send_bytes = sendto(sockfd, "Ping!", BUFFER_SIZE, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (send_bytes < 0) {
      perror("Error sending ping");
      exit(1);
    }

    // Receive the ping response
    recv_bytes = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&servaddr, NULL);
    if (recv_bytes < 0) {
      perror("Error receiving ping response");
      exit(1);
    }

    // Increment the ping count
    ping_count++;

    // Print the ping response
    printf("Ping %d: Response received: %s\n", ping_count, buffer);
  }

  // Close the socket
  close(sockfd);

  return 0;
}