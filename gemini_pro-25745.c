//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return -1;
  }

  // Connect to the SMTP server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(25);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return -1;
  }

  // Send the EHLO command
  char buffer[1024];
  sprintf(buffer, "EHLO %s\r\n", "localhost");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  // Receive the EHLO response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return -1;
  }

  // Send the MAIL FROM command
  sprintf(buffer, "MAIL FROM: %s\r\n", "sender@example.com");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  // Receive the MAIL FROM response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return -1;
  }

  // Send the RCPT TO command
  sprintf(buffer, "RCPT TO: %s\r\n", "recipient@example.com");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  // Receive the RCPT TO response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return -1;
  }

  // Send the DATA command
  sprintf(buffer, "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  // Receive the DATA response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return -1;
  }

  // Send the email body
  sprintf(buffer, "Subject: %s\r\n", "Test email");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  sprintf(buffer, "From: %s\r\n", "sender@example.com");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  sprintf(buffer, "To: %s\r\n", "recipient@example.com");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  sprintf(buffer, "\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  sprintf(buffer, "This is a test email.\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  sprintf(buffer, ".\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  // Receive the DATA response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return -1;
  }

  // Send the QUIT command
  sprintf(buffer, "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return -1;
  }

  // Receive the QUIT response
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return -1;
  }

  // Close the socket
  close(sockfd);

  return 0;
}