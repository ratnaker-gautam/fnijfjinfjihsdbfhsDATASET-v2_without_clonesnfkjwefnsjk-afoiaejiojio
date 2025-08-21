//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/tcp.h>

#define PORT 25

int main() {
  // Create a socket
  int sockfd;
  struct sockaddr_in servaddr;
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("ERROR connecting");
    exit(EXIT_FAILURE);
  }

  // Send a simple email message
  char message[256];
  strcpy(message, "Subject: Test Message\n\nThis is a test message.");

  // Send the message to the server
  send(sockfd, message, strlen(message), 0);

  // Receive the server's response
  char response[256];
  recv(sockfd, response, 256, 0);

  // Close the connection
  close(sockfd);

  printf("Response: %s\n", response);

  return 0;
}