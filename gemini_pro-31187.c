//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAIL_PORT 25
#define MAIL_FROM "sender@example.com"
#define MAIL_TO "recipient@example.com"
#define MAIL_SUBJECT "Test Email"
#define MAIL_MESSAGE "Hello, world!\nThis is a test email from a SMTP client written in C."

int main() {
  int sockfd;
  struct sockaddr_in servaddr;
  char buffer[1024];
  int n;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(MAIL_PORT);
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Receive the welcome message
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buffer);

  // Send the HELO command
  n = send(sockfd, "HELO world\r\n", 12, 0);
  if (n < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the HELO response
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buffer);

  // Send the MAIL FROM command
  n = send(sockfd, "MAIL FROM: <" MAIL_FROM ">\r\n", 30, 0);
  if (n < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the MAIL FROM response
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buffer);

  // Send the RCPT TO command
  n = send(sockfd, "RCPT TO: <" MAIL_TO ">\r\n", 29, 0);
  if (n < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the RCPT TO response
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buffer);

  // Send the DATA command
  n = send(sockfd, "DATA\r\n", 6, 0);
  if (n < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the DATA response
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buffer);

  // Send the email message
  n = send(sockfd, "Subject: " MAIL_SUBJECT "\r\n\r\n" MAIL_MESSAGE "\r\n.", 91, 0);
  if (n < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the email response
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buffer);

  // Send the QUIT command
  n = send(sockfd, "QUIT\r\n", 6, 0);
  if (n < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the QUIT response
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}