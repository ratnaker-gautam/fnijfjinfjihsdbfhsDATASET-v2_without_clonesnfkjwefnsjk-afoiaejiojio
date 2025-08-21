//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SMTP_PORT 25

int main(int argc, char **argv) {
  if (argc != 4) {
    printf("Usage: %s <server> <from> <to>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *server = argv[1];
  char *from = argv[2];
  char *to = argv[3];

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(SMTP_PORT);
  if (inet_pton(AF_INET, server, &addr.sin_addr) <= 0) {
    perror("inet_pton");
    return EXIT_FAILURE;
  }

  if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  char buf[1024];
  int n;

  // Receive server greeting
  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  // Send HELO command
  snprintf(buf, sizeof(buf), "HELO localhost\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Receive server response
  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  // Send MAIL FROM command
  snprintf(buf, sizeof(buf), "MAIL FROM: <%s>\r\n", from);
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Receive server response
  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  // Send RCPT TO command
  snprintf(buf, sizeof(buf), "RCPT TO: <%s>\r\n", to);
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Receive server response
  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  // Send DATA command
  snprintf(buf, sizeof(buf), "DATA\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Receive server response
  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  // Send email message
  snprintf(buf, sizeof(buf), "From: %s\r\n", from);
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  snprintf(buf, sizeof(buf), "To: %s\r\n", to);
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  snprintf(buf, sizeof(buf), "Subject: Test Email\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  snprintf(buf, sizeof(buf), "\r\nThis is a test email.\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // End email message
  snprintf(buf, sizeof(buf), ".\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Receive server response
  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  // Send QUIT command
  snprintf(buf, sizeof(buf), "QUIT\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Receive server response
  n = read(sockfd, buf, sizeof(buf) - 1);
  if (n == -1) {
    perror("read");
    return EXIT_FAILURE;
  }
  buf[n] = '\0';
  printf("%s", buf);

  close(sockfd);

  return EXIT_SUCCESS;
}