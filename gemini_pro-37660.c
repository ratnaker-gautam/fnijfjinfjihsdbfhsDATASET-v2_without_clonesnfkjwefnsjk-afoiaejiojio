//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

// Define the port number for the server
#define PORT 8080

// Main function
int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
  servaddr.sin_port = htons(PORT);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Get the user input
  char input[1024];
  printf("Enter your message: ");
  fgets(input, sizeof(input), stdin);

  // Send the input to the server
  if (send(sockfd, input, strlen(input), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the server
  char response[1024];
  if (recv(sockfd, response, sizeof(response), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the response
  printf("Server response: %s\n", response);

  // Close the socket
  close(sockfd);

  return 0;
}