//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define IMAP_PORT 143

int main() {
  int sockfd, n;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(1);
  }

  // Set up the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(IMAP_PORT);
  servaddr.sin_addr.s_addr = INADDR_ANY;

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Send a LOGIN command
  sprintf(buffer, "LOGIN username password\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  // Read the server's response
  if ((n = recv(sockfd, buffer, sizeof(buffer), 0)) < 0) {
    perror("recv");
    exit(1);
  }

  // Print the server's response
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}