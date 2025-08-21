//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main() {
  int sockfd;
  struct sockaddr_in servaddr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SMTP_PORT);
  if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(EXIT_FAILURE);
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  char buf[1024];
  recv(sockfd, buf, sizeof(buf), 0);
  printf("%s", buf);

  char *helo = "HELO example.com\r\n";
  send(sockfd, helo, strlen(helo), 0);
  recv(sockfd, buf, sizeof(buf), 0);
  printf("%s", buf);

  char *mailfrom = "MAIL FROM: <sender@example.com>\r\n";
  send(sockfd, mailfrom, strlen(mailfrom), 0);
  recv(sockfd, buf, sizeof(buf), 0);
  printf("%s", buf);

  char *rcptto = "RCPT TO: <recipient@example.com>\r\n";
  send(sockfd, rcptto, strlen(rcptto), 0);
  recv(sockfd, buf, sizeof(buf), 0);
  printf("%s", buf);

  char *data = "DATA\r\n";
  send(sockfd, data, strlen(data), 0);
  recv(sockfd, buf, sizeof(buf), 0);
  printf("%s", buf);

  char *message = "Subject: Test Message\r\n\r\nThis is a test message.\r\n";
  send(sockfd, message, strlen(message), 0);
  recv(sockfd, buf, sizeof(buf), 0);
  printf("%s", buf);

  char *quit = "QUIT\r\n";
  send(sockfd, quit, strlen(quit), 0);
  recv(sockfd, buf, sizeof(buf), 0);
  printf("%s", buf);

  close(sockfd);

  return 0;
}