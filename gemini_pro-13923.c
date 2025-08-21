//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
  int sockfd, n;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket creation failed");
    exit(1);
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt failed");
    exit(1);
  }

  // Initialize the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
  servaddr.sin_port = htons(PORT);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0) {
    perror("connection with the server failed");
    exit(1);
  }

  // Send a message to the server
  char *message = "Hello from client";
  n = write(sockfd, message, strlen(message));
  if (n == -1) {
    perror("write failed");
    exit(1);
  }

  // Receive a message from the server
  n = read(sockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read failed");
    exit(1);
  }

  // Print the message received from the server
  printf("Message from server: %s\n", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}