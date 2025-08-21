//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 25
#define SERVER_ADDR "127.0.0.1"
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
  int sockfd;
  struct sockaddr_in servaddr;
  char buf[MAX_LINE];

  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket error");
    exit(1);
  }

  // Set up the server address
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SERVER_PORT);
  if (inet_pton(AF_INET, SERVER_ADDR, &servaddr.sin_addr) <= 0) {
    perror("inet_pton error");
    exit(1);
  }

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect error");
    exit(1);
  }

  // Here we pretend to be sending a mail

  // Send the HELO command
  sprintf(buf, "HELO %s\r\n", argv[1]);
  if (write(sockfd, buf, strlen(buf)) < 0) {
    perror("write error");
    exit(1);
  }
  if (read(sockfd, buf, MAX_LINE) < 0) {
    perror("read error");
    exit(1);
  }
  printf("%s", buf);

  // Send the MAIL FROM command
  sprintf(buf, "MAIL FROM: %s\r\n", argv[2]);
  if (write(sockfd, buf, strlen(buf)) < 0) {
    perror("write error");
    exit(1);
  }
  if (read(sockfd, buf, MAX_LINE) < 0) {
    perror("read error");
    exit(1);
  }
  printf("%s", buf);

  // Send the RCPT TO command
  sprintf(buf, "RCPT TO: %s\r\n", argv[3]);
  if (write(sockfd, buf, strlen(buf)) < 0) {
    perror("write error");
    exit(1);
  }
  if (read(sockfd, buf, MAX_LINE) < 0) {
    perror("read error");
    exit(1);
  }
  printf("%s", buf);

  // Send the DATA command
  sprintf(buf, "DATA\r\n");
  if (write(sockfd, buf, strlen(buf)) < 0) {
    perror("write error");
    exit(1);
  }
  if (read(sockfd, buf, MAX_LINE) < 0) {
    perror("read error");
    exit(1);
  }
  printf("%s", buf);

  // Send the mail body
  sprintf(buf, "Subject: %s\r\n\r\n%s\r\n.\r\n", argv[4], argv[5]);
  if (write(sockfd, buf, strlen(buf)) < 0) {
    perror("write error");
    exit(1);
  }
  if (read(sockfd, buf, MAX_LINE) < 0) {
    perror("read error");
    exit(1);
  }
  printf("%s", buf);

  // Send the QUIT command
  sprintf(buf, "QUIT\r\n");
  if (write(sockfd, buf, strlen(buf)) < 0) {
    perror("write error");
    exit(1);
  }
  if (read(sockfd, buf, MAX_LINE) < 0) {
    perror("read error");
    exit(1);
  }
  printf("%s", buf);

  // Close the socket
  close(sockfd);

  return 0;
}