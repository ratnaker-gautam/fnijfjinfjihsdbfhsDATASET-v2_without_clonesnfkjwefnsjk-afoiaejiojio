//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd;
  struct sockaddr_in servaddr;
  char buf[BUFSIZ];

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(25);  // SMTP port
  if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(EXIT_FAILURE);
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Read the server's greeting
  if (recv(sockfd, buf, BUFSIZ, 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buf);

  // Send the HELO command
  snprintf(buf, BUFSIZ, "HELO localhost\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Read the server's response
  if (recv(sockfd, buf, BUFSIZ, 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buf);

  // Send the MAIL FROM command
  snprintf(buf, BUFSIZ, "MAIL FROM: <sender@localhost>\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Read the server's response
  if (recv(sockfd, buf, BUFSIZ, 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buf);

  // Send the RCPT TO command
  snprintf(buf, BUFSIZ, "RCPT TO: <recipient@localhost>\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Read the server's response
  if (recv(sockfd, buf, BUFSIZ, 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buf);

  // Send the DATA command
  snprintf(buf, BUFSIZ, "DATA\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Read the server's response
  if (recv(sockfd, buf, BUFSIZ, 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buf);

  // Send the email message
  snprintf(buf, BUFSIZ, "Subject: Test email\r\n\nThis is a test email.\r\n.\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Read the server's response
  if (recv(sockfd, buf, BUFSIZ, 0) < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }
  printf("%s", buf);

  // Send the QUIT command
  snprintf(buf, BUFSIZ, "QUIT\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Close the socket
  close(sockfd);

  return 0;
}