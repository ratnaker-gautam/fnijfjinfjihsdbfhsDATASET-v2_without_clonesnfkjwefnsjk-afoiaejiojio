//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// A function to print the bits of a number
void print_bits(unsigned int num) {
  for (int i = 31; i >= 0; i--) {
    printf("%d", (num >> i) & 1);
  }
  printf("\n");
}

// A function to calculate the Hamming distance between two numbers
int hamming_distance(unsigned int num1, unsigned int num2) {
  unsigned int xor = num1 ^ num2;
  int distance = 0;
  while (xor) {
    if (xor & 1) {
      distance++;
    }
    xor >>= 1;
  }
  return distance;
}

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to an address and port
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(54321);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Receive a message from the client
  char buffer[1024];
  int nbytes;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  nbytes = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&client_addr, &client_addr_len);
  if (nbytes == -1) {
    perror("recvfrom");
    return EXIT_FAILURE;
  }

  // Print the message received from the client
  printf("Received message: %s\n", buffer);

  // Calculate the Hamming distance between the message received from the client and the expected message
  unsigned int expected_message = 0x12345678;
  int distance = hamming_distance(expected_message, atoi(buffer));

  // Print the Hamming distance
  printf("Hamming distance: %d\n", distance);

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}