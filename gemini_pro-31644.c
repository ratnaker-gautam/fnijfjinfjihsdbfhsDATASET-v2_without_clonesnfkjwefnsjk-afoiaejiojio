//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

// Define the server address and port
#define SERVER_ADDR "192.168.1.1"
#define SERVER_PORT 80

// Define the buffer size
#define BUFFER_SIZE 1024

// Define the number of iterations
#define ITERATIONS 10

// Declare the main function
int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  // Set the socket to non-blocking
  int flags = fcntl(sockfd, F_GETFL, 0);
  if (flags < 0) {
    perror("fcntl");
    exit(1);
  }
  if (fcntl(sockfd, F_SETFL, flags | O_NONBLOCK) < 0) {
    perror("fcntl");
    exit(1);
  }

  // Connect to the server
  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SERVER_PORT);
  servaddr.sin_addr.s_addr = inet_addr(SERVER_ADDR);
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Send data to the server
  char buffer[BUFFER_SIZE];
  for (int i = 0; i < ITERATIONS; i++) {
    // Generate random data
    for (int j = 0; j < BUFFER_SIZE; j++) {
      buffer[j] = rand() % 256;
    }

    // Send the data
    if (send(sockfd, buffer, BUFFER_SIZE, 0) < 0) {
      perror("send");
      exit(1);
    }
  }

  // Receive data from the server
  for (int i = 0; i < ITERATIONS; i++) {
    // Receive the data
    if (recv(sockfd, buffer, BUFFER_SIZE, 0) < 0) {
      perror("recv");
      exit(1);
    }
  }

  // Close the socket
  close(sockfd);

  return 0;
}