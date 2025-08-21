//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: ultraprecise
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
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SMTP_PORT);
  if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    close(sockfd);
    return EXIT_FAILURE;
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    close(sockfd);
    return EXIT_FAILURE;
  }

  char buf[1024];
  int n;

  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n < 0) {
    perror("read");
    close(sockfd);
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  strcpy(buf, "HELO localhost\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n < 0) {
    perror("read");
    close(sockfd);
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  strcpy(buf, "MAIL FROM: <user@localhost>\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n < 0) {
    perror("read");
    close(sockfd);
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  strcpy(buf, "RCPT TO: <recipient@example.com>\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n < 0) {
    perror("read");
    close(sockfd);
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  strcpy(buf, "DATA\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n < 0) {
    perror("read");
    close(sockfd);
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  strcpy(buf, "Subject: Test email\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  strcpy(buf, "From: user@localhost\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  strcpy(buf, "To: recipient@example.com\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  strcpy(buf, "\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  strcpy(buf, "This is a test email.\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  strcpy(buf, ".\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n < 0) {
    perror("read");
    close(sockfd);
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  strcpy(buf, "QUIT\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return EXIT_FAILURE;
  }

  close(sockfd);
  return EXIT_SUCCESS;
}