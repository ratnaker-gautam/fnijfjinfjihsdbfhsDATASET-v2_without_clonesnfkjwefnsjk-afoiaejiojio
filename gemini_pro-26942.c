//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main(int argc, char *argv[]) {
  if (argc != 5) {
    fprintf(stderr, "Usage: %s <server> <sender> <recipient> <message>\n", argv[0]);
    return 1;
  }

  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  // Connect to the server
  struct sockaddr_in serveraddr;
  memset(&serveraddr, 0, sizeof(serveraddr));
  serveraddr.sin_family = AF_INET;
  serveraddr.sin_port = htons(SMTP_PORT);
  if (inet_pton(AF_INET, argv[1], &serveraddr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }

  if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
    perror("connect");
    return 1;
  }

  // Receive the welcome message
  char buf[1024];
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Send the HELO command
  snprintf(buf, sizeof(buf), "HELO %s\r\n", argv[0]);
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the HELO response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Send the MAIL FROM command
  snprintf(buf, sizeof(buf), "MAIL FROM:<%s>\r\n", argv[2]);
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the MAIL FROM response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Send the RCPT TO command
  snprintf(buf, sizeof(buf), "RCPT TO:<%s>\r\n", argv[3]);
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the RCPT TO response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Send the DATA command
  snprintf(buf, sizeof(buf), "DATA\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the DATA response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Send the message
  snprintf(buf, sizeof(buf), "%s\r\n", argv[4]);
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Send the QUIT command
  snprintf(buf, sizeof(buf), "QUIT\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the QUIT response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Close the socket
  close(sockfd);

  return 0;
}