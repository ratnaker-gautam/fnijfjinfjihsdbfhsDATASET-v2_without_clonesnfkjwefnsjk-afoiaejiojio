//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT  25

int main(int argc, char *argv[]) {
  int sockfd;
  struct sockaddr_in servaddr;
  char buf[1024];

  if (argc != 3) {
    fprintf(stderr, "Usage: %s <server> <message>\n", argv[0]);
    exit(1);
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SMTP_PORT);
  if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(1);
  }

  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    exit(1);
  }

  printf("%s", buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "HELO %s\r\n", argv[1]);
  if (write(sockfd, buf, strlen(buf)) == -1) {
    perror("write");
    exit(1);
  }

  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    exit(1);
  }

  printf("%s", buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "MAIL FROM: <%s>\r\n", argv[2]);
  if (write(sockfd, buf, strlen(buf)) == -1) {
    perror("write");
    exit(1);
  }

  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    exit(1);
  }

  printf("%s", buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "RCPT TO: <%s>\r\n", argv[2]);
  if (write(sockfd, buf, strlen(buf)) == -1) {
    perror("write");
    exit(1);
  }

  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    exit(1);
  }

  printf("%s", buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "DATA\r\n");
  if (write(sockfd, buf, strlen(buf)) == -1) {
    perror("write");
    exit(1);
  }

  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    exit(1);
  }

  printf("%s", buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "%s\r\n.\r\n", argv[3]);
  if (write(sockfd, buf, strlen(buf)) == -1) {
    perror("write");
    exit(1);
  }

  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    exit(1);
  }

  printf("%s", buf);

  memset(buf, 0, sizeof(buf));
  snprintf(buf, sizeof(buf), "QUIT\r\n");
  if (write(sockfd, buf, strlen(buf)) == -1) {
    perror("write");
    exit(1);
  }

  memset(buf, 0, sizeof(buf));
  if (read(sockfd, buf, sizeof(buf)) == -1) {
    perror("read");
    exit(1);
  }

  printf("%s", buf);

  close(sockfd);

  return 0;
}