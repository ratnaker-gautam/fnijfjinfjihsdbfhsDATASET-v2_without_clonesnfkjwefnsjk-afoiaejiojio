//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 1024

int main() {
  int sockfd, newsockfd, clientlen;
  struct sockaddr_in server_addr, client_addr;
  char packet[MAX_PACKET_SIZE];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  clientlen = sizeof(client_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
  if (newsockfd < 0) {
    perror("Error accepting client");
    exit(1);
  }

  // Receive a packet
  recv(newsockfd, packet, MAX_PACKET_SIZE, 0);

  // Print the packet contents
  printf("Received packet from %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);
  printf("Packet contents:\n");
  printf("%s\n", packet);

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}