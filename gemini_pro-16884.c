//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
  int sockfd;
  struct sockaddr_in servaddr;
  char buffer[1024];

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    return 1;
  }

  // Set the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send the HELO command
  strcpy(buffer, "HELO localhost");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Print the server response
  printf("%s\n", buffer);

  // Send the MAIL FROM command
  strcpy(buffer, "MAIL FROM: <sender@localhost>");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Print the server response
  printf("%s\n", buffer);

  // Send the RCPT TO command
  strcpy(buffer, "RCPT TO: <recipient@localhost>");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Print the server response
  printf("%s\n", buffer);

  // Send the DATA command
  strcpy(buffer, "DATA");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Print the server response
  printf("%s\n", buffer);

  // Send the email message
  strcpy(buffer, "Subject: Test Email\n\nThis is a test email.\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Send the QUIT command
  strcpy(buffer, "QUIT");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Print the server response
  printf("%s\n", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}