//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5000

int main() {
  // Create a socket.
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("socket() failed");
    exit(1);
  }

  // Set the socket options.
  int optval = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
    perror("setsockopt() failed");
    exit(1);
  }

  // Bind the socket to the port.
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind() failed");
    exit(1);
  }

  // Create a buffer for the data.
  char buffer[1024];

  // Loop forever, listening for data.
  while (1) {
    // Receive data from the socket.
    socklen_t addrlen = sizeof(addr);
    int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&addr, &addrlen);
    if (n < 0) {
      perror("recvfrom() failed");
      exit(1);
    }

    // Print the data to the console.
    printf("%s\n", buffer);
  }

  // Close the socket.
  close(sockfd);

  return 0;
}