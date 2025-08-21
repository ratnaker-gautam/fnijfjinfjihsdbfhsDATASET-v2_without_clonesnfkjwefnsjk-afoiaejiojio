//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: asynchronous
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define SMTP_PORT 25
#define SMTP_BANNER "220 "
#define SMTP_OK "250 "
#define SMTP_QUIT "221 "
#define SMTP_DATA "354 "
#define SMTP_RCPT "250 "
#define SMTP_FROM "250 "
#define SMTP_SUBJECT "250 "
#define SMTP_BODY "250 "

int main() {
  int sockfd;
  struct sockaddr_in servaddr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SMTP_PORT);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(1);
  }

  char buf[1024];
  int n;

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  if (strncmp(buf, SMTP_BANNER, strlen(SMTP_BANNER)) != 0) {
    fprintf(stderr, "Unexpected SMTP banner: %s", buf);
    exit(1);
  }

  // Send HELO
  strcpy(buf, "HELO myhost.com\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  if (strncmp(buf, SMTP_OK, strlen(SMTP_OK)) != 0) {
    fprintf(stderr, "Unexpected SMTP response: %s", buf);
    exit(1);
  }

  // Send MAIL FROM
  strcpy(buf, "MAIL FROM: <sender@myhost.com>\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  if (strncmp(buf, SMTP_OK, strlen(SMTP_OK)) != 0) {
    fprintf(stderr, "Unexpected SMTP response: %s", buf);
    exit(1);
  }

  // Send RCPT TO
  strcpy(buf, "RCPT TO: <recipient@myhost.com>\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  if (strncmp(buf, SMTP_RCPT, strlen(SMTP_RCPT)) != 0) {
    fprintf(stderr, "Unexpected SMTP response: %s", buf);
    exit(1);
  }

  // Send DATA
  strcpy(buf, "DATA\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  if (strncmp(buf, SMTP_DATA, strlen(SMTP_DATA)) != 0) {
    fprintf(stderr, "Unexpected SMTP response: %s", buf);
    exit(1);
  }

  // Send message body
  strcpy(buf, "Subject: Hello World\r\n\r\nThis is a test message.\r\n.\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  if (strncmp(buf, SMTP_OK, strlen(SMTP_OK)) != 0) {
    fprintf(stderr, "Unexpected SMTP response: %s", buf);
    exit(1);
  }

  // Send QUIT
  strcpy(buf, "QUIT\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  if (strncmp(buf, SMTP_QUIT, strlen(SMTP_QUIT)) != 0) {
    fprintf(stderr, "Unexpected SMTP response: %s", buf);
    exit(1);
  }

  close(sockfd);

  return 0;
}