//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: futuristic
// Quantum Port Scanner v1.0.0

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the target host and port range
#define TARGET_HOST "127.0.0.1"
#define PORT_START 1
#define PORT_END 65535

// Colors for terminal output
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_WHITE "\033[37m"
#define COLOR_RESET "\033[0m"

// Main function
int main() {
  // Initialize the target host
  struct sockaddr_in target;
  target.sin_family = AF_INET;
  target.sin_addr.s_addr = inet_addr(TARGET_HOST);

  // Create the socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Connect to the target host
  if (connect(sockfd, (struct sockaddr *)&target, sizeof(target)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Scan the port range
  for (int port = PORT_START; port <= PORT_END; port++) {
    // Set the port number
    target.sin_port = htons(port);

    // Send a probe packet
    if (send(sockfd, "PROBE", 5, 0) == -1) {
      perror("send");
      exit(EXIT_FAILURE);
    }

    // Receive the response
    char buffer[1024];
    int nbytes = recv(sockfd, buffer, sizeof(buffer), 0);
    if (nbytes == -1) {
      perror("recv");
      exit(EXIT_FAILURE);
    }

    // Process the response
    if (nbytes > 0) {
      printf("[%s%d%s] %s%s\n", COLOR_GREEN, port, COLOR_RESET, COLOR_BLUE, buffer);
    } else {
      printf("[%s%d%s] %sNo response\n", COLOR_YELLOW, port, COLOR_RESET, COLOR_RED);
    }
  }

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}