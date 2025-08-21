//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 25

int main() {
  int sockfd, n;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  // Set up the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  // Send a HELO command
  strcpy(buffer, "HELO example.com");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Read the server's response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }

  // Print the server's response
  printf("%s", buffer);

  // Send a MAIL FROM command
  strcpy(buffer, "MAIL FROM: <example@example.com>");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Read the server's response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }

  // Print the server's response
  printf("%s", buffer);

  // Send a RCPT TO command
  strcpy(buffer, "RCPT TO: <example@example.com>");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Read the server's response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }

  // Print the server's response
  printf("%s", buffer);

  // Send a DATA command
  strcpy(buffer, "DATA");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Read the server's response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }

  // Print the server's response
  printf("%s", buffer);

  // Send the email body
  strcpy(buffer, "This is the email body.");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Send a period to indicate the end of the email body
  strcpy(buffer, ".");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Read the server's response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }

  // Print the server's response
  printf("%s", buffer);

  // Send a QUIT command
  strcpy(buffer, "QUIT");
  n = write(sockfd, buffer, strlen(buffer));
  if (n < 0) {
    perror("write");
    exit(1);
  }

  // Read the server's response
  n = read(sockfd, buffer, sizeof(buffer));
  if (n < 0) {
    perror("read");
    exit(1);
  }

  // Print the server's response
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}