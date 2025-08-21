//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
  // Create a socket descriptor
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt)) == -1) {
    perror("setsockopt");
    exit(1);
  }

  // Bind the socket to the broadcast address
  struct sockaddr_in broadcast_addr;
  memset(&broadcast_addr, 0, sizeof(broadcast_addr));
  broadcast_addr.sin_family = AF_INET;
  broadcast_addr.sin_addr.s_addr = htonl(INADDR_BROADCAST);
  broadcast_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *) &broadcast_addr, sizeof(broadcast_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Receive data from the broadcast address
  char buffer[BUFFER_SIZE];
  struct sockaddr_in recv_addr;
  socklen_t recv_addr_len = sizeof(recv_addr);
  while (1) {
    int n = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, (struct sockaddr *) &recv_addr, &recv_addr_len);
    if (n == -1) {
      perror("recvfrom");
      exit(1);
    }
    printf("Received %d bytes from %s:%d\n", n, inet_ntoa(recv_addr.sin_addr), ntohs(recv_addr.sin_port));
    printf("Data: %s\n", buffer);
  }

  // Close the socket
  close(sockfd);

  return 0;
}