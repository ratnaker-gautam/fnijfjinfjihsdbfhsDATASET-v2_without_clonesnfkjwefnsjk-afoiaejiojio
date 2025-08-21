//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Define the port number
#define PORT 8080

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("Failed to create socket");
    return EXIT_FAILURE;
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
    perror("Failed to set socket options");
    return EXIT_FAILURE;
  }

  // Bind the socket to the port
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Failed to bind socket");
    return EXIT_FAILURE;
  }

  // Read data from the client
  char buffer[1024];
  int len;
  struct sockaddr_in cliaddr;
  socklen_t clilen = sizeof(cliaddr);
  while (1) {
    len = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&cliaddr, &clilen);
    if (len < 0) {
      perror("Failed to read from socket");
      return EXIT_FAILURE;
    }

    // Process the data
    printf("Received data from %s:%d: %s\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port), buffer);

    // Send data back to the client
    if (sendto(sockfd, buffer, len, 0, (struct sockaddr *)&cliaddr, clilen) < 0) {
      perror("Failed to write to socket");
      return EXIT_FAILURE;
    }
  }

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}