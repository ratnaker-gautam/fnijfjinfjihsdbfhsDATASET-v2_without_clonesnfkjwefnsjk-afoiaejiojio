//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  // Define the target host and port
  char host[] = "localhost";
  int port = 8080;

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Connect to the target host and port
  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(port);
  servaddr.sin_addr.s_addr = inet_addr(host);
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send a message to the server
  char message[] = "Hello, world!";
  if (send(sockfd, message, strlen(message), 0) < 0) {
    perror("Error sending message");
    exit(1);
  }

  // Receive a message from the server
  char buffer[MAX_BUFFER_SIZE];
  int bytes_received = recv(sockfd, buffer, MAX_BUFFER_SIZE, 0);
  if (bytes_received < 0) {
    perror("Error receiving message");
    exit(1);
  }

  // Print the received message
  printf("Received message: %s\n", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}