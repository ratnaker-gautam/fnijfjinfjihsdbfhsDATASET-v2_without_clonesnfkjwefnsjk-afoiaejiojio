//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: happy
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PACKET_SIZE 1024

int main() {
  int sockfd, clientfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_PACKET_SIZE];
  int packet_size, received_bytes, total_received_bytes = 0;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  server_addr.sin_port = htons(5000);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (clientfd < 0) {
    perror("Error accepting client connection");
    exit(1);
  }

  // Receive packets
  while (received_bytes = recv(clientfd, buffer, MAX_PACKET_SIZE, 0) > 0) {
    packet_size = received_bytes;
    total_received_bytes += packet_size;
    printf("Received packet of size %d bytes.\n", packet_size);
  }

  // Close the connection
  close(clientfd);

  // Print the total number of received bytes
  printf("Total number of received bytes: %d\n", total_received_bytes);

  return 0;
}