//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SMTP_PORT 25

int main() {
  // Socket creation
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }
  
  // Socket configuration
  struct sockaddr_in servaddr;
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
  servaddr.sin_port = htons(SMTP_PORT);
  
  // Connect to the SMTP server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) != 0) {
    perror("connect");
    return EXIT_FAILURE;
  }
  
  // HELO command
  char buffer[1024];
  snprintf(buffer, sizeof(buffer), "HELO localhost\r\n");
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }
  if (read(sockfd, buffer, sizeof(buffer)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);
  
  // MAIL FROM command
  snprintf(buffer, sizeof(buffer), "MAIL FROM: <sender@example.com>\r\n");
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }
  if (read(sockfd, buffer, sizeof(buffer)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);
  
  // RCPT TO command
  snprintf(buffer, sizeof(buffer), "RCPT TO: <receiver@example.com>\r\n");
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }
  if (read(sockfd, buffer, sizeof(buffer)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);
  
  // DATA command
  snprintf(buffer, sizeof(buffer), "DATA\r\n");
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }
  if (read(sockfd, buffer, sizeof(buffer)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);
  
  // Message body
  snprintf(buffer, sizeof(buffer), "Subject: Test message\n\nThis is a test message.\n");
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }
  
  // End of message
  snprintf(buffer, sizeof(buffer), ".\r\n");
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }
  
  // Read the response from the server
  if (read(sockfd, buffer, sizeof(buffer)) == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);
  
  // QUIT command
  snprintf(buffer, sizeof(buffer), "QUIT\r\n");
  if (write(sockfd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return EXIT_FAILURE;
  }
  
  // Close the socket
  close(sockfd);
  
  return EXIT_SUCCESS;
}