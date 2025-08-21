//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 25
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
  int sockfd, n;
  char buffer[BUFSIZE];
  struct sockaddr_in servaddr;

  if (argc != 3) {
    printf("Usage: %s <host> <port>\n", argv[0]);
    return 1;
  }

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    printf("Error: cannot create socket\n");
    return 1;
  }

  // Set up the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
    printf("Error: invalid IP address\n");
    return 1;
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    printf("Error: cannot connect to server\n");
    return 1;
  }

  // Send the EHLO command
  sprintf(buffer, "EHLO %s\r\n", argv[2]);
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n < 0) {
    printf("Error: cannot send EHLO command\n");
    return 1;
  }

  // Receive the server response
  n = recv(sockfd, buffer, BUFSIZE, 0);
  if (n < 0) {
    printf("Error: cannot receive server response\n");
    return 1;
  }

  // Print the server response
  printf("Server response: %s\n", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}