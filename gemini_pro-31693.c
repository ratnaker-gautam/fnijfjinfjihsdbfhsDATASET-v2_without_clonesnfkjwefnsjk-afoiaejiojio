//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
  int sockfd;
  char buffer[MAXLINE];
  char *hello = "Hello from client";
  struct sockaddr_in servaddr;

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect failed");
    exit(EXIT_FAILURE);
  }

  // Send a message to the server
  send(sockfd, hello, strlen(hello), 0);

  // Receive a message from the server
  int n, len;
  while ((n = recv(sockfd, buffer, MAXLINE, 0)) > 0) {
    len = strlen(buffer);
    buffer[len] = '\0';
    printf("Server: %s\n", buffer);
  }

  // Close the socket
  close(sockfd);
  return 0;
}